
#include "engine/save.h"
#pragma bank 255

#include <gb/gb.h>
#include <stdint.h>

#include "engine/engine.h"
#include "menu/menu.h"
#include "engine/hud.h"
#include "helpers.h" 

#define MENU_ITEM_COUNT 3
#define MENU_BOX_HEIGHT 6
#define ARROW_BLINK_MASK 0x20
#define RESET_FLIP_MASK 0x00

#define A_START "PRESS A TO START"
#define MENU_TITLE "GAME MENU"
#define BEST_SCORE "BEST SCORE:"

static const unsigned char menu_box_template[] = {
    '+', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '+',
    '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|',
    '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|',
    '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|',
    '|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|',
    '+', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '+'
};

static const unsigned char sprite_arrow_left[] = {
    0x08,0x08, 0x18,0x18, 0x38,0x38, 0x78,0x78,
    0x38,0x38, 0x18,0x18, 0x08,0x08, 0x00,0x00
};

static uint8_t menu_selection = 0;
static MenuData menu_items[MENU_ITEM_COUNT] = {
    { "Bullet Hell", 0, 0, STATE_BULLET_HELL },
    { "Flappy Bird", 0, 0, STATE_FLAPPY_BIRD },
    { "Coin Flipper", 0, 0, STATE_COIN_FLIP },
};


static GameState select_game_state(uint8_t menu_selection)
{
    if (menu_selection == 0) {
        e_ctx.current_game_mask = BH_GAME_MASK;
        return STATE_BULLET_HELL; 
    }

    if (menu_selection == 1) {
        e_ctx.current_game_mask = FB_GAME_MASK;
        return STATE_FLAPPY_BIRD;
    }

    if (menu_selection == 2) {
        e_ctx.current_game_mask = CF_GAME_MASK;
        return STATE_COIN_FLIP;
    }

    return STATE_MENU;
}

static uint16_t get_menu_high_score(uint8_t game_id, uint8_t rank)
{
    if (rank >= 3) {
        return 0;
    }

    switch (game_id) {
        case STATE_BULLET_HELL:
            return perst_data.top_scores_bh[rank].hs;
        case STATE_FLAPPY_BIRD:
            return perst_data.top_scores_fb[rank].hs;
        case STATE_COIN_FLIP:
            return perst_data.top_scores_cf[rank].hs;
        default:
            return 0;
    }
}

static void draw_menu_box(void)
{
    unsigned char box_tiles[96];
    
    for (uint8_t i = 0; i < 96; i++) {
        box_tiles[i] = (unsigned char)(menu_box_template[i] - ' ') + font_offset;
    }
 
    engine_set_bkg_tiles(2, CAROUSEL_Y, 16, MENU_BOX_HEIGHT, box_tiles);
}

static void draw_selection_pips(void)
{
    for (uint8_t i = 0; i < 3; i++) {
        char pip = (i == menu_selection) ? 'x' : 'o';
        unsigned char pip_tile = (unsigned char)(pip - ' ') + font_offset;
        engine_set_bkg_tiles(5 + (i * 4), CAROUSEL_Y + MENU_BOX_HEIGHT + 1, 1, 1, &pip_tile);
    }
}

static void draw_menu_arrows(void)
{
    if ((sys_time & ARROW_BLINK_MASK) == 0) {
        engine_hide_sprite(0);
        engine_hide_sprite(1);
        return;
    }

    engine_set_sprite_data(0, 1, sprite_arrow_left);
    engine_set_sprite_tile(0, 0);
    engine_set_sprite_tile(1, 0);

    engine_flip_sprite(1, S_FLIPX);

    uint8_t arrow_y = ((CAROUSEL_Y + MENU_BOX_HEIGHT) * 8) + 16;
    engine_move_sprite(0, 16, arrow_y + 12);
    engine_move_sprite(1, 152, arrow_y + 12);
}

static void draw_menu_content(void)
{
    ENABLE_RAM;
    SWITCH_RAM(0);

    const MenuData *current_item = &menu_items[menu_selection];
    unsigned char buffer[15];

    engine_clear_screen(0, CAROUSEL_Y - 2, 20, MENU_BOX_HEIGHT + 3, 0x00);

    uint8_t title_len = str_len(current_item->game_title);
    uint8_t title_start = (20 - title_len) / 2;

    hud_draw_bg_text(title_start + 1, CAROUSEL_Y - 1, current_item->game_title);
    draw_menu_box();
    hud_draw_bg_text(3, CAROUSEL_Y + 2, BEST_SCORE);

    for (uint8_t i = 0; i < 1; i++) {
        uint16_t high_score = get_menu_high_score(current_item->game_id, i);
        uint8_t score_len = uint_to_str(high_score, buffer);
        buffer[score_len] = '\0';

        unsigned char line[12];
        line[0] = ' ';

        for (uint8_t j = 0; j <= score_len; j++) {
            line[1 + j] = buffer[j];
        }
        line[1 + score_len] = '\0';

       hud_draw_bg_text(5 + str_len(BEST_SCORE) - str_len((const char *)line), CAROUSEL_Y + 2 + i, (const char *)line);
    }

    DISABLE_RAM;

    draw_menu_arrows();
    draw_selection_pips();
}

static void draw_static_ui(void)
{
    engine_clear_screen(0, 0, 20, 18, 0x00);

    hud_draw_bg_text(5, 2, MENU_TITLE);
    hud_draw_bg_text(2, 15, A_START);
}

void init_menu(void) __banked
{
    menu_selection = 0;

    draw_static_ui();
    draw_menu_content();
}

void update_menu(void) __banked
{
    uint8_t changed = FALSE;

    if ((e_ctx.input & J_RIGHT) && !(e_ctx.prev_input & J_RIGHT)) {
        menu_selection = (menu_selection + 1u) % MENU_ITEM_COUNT;
        changed = TRUE;
    } else if ((e_ctx.input & J_LEFT) && !(e_ctx.prev_input & J_LEFT)) {
        menu_selection = (menu_selection + MENU_ITEM_COUNT -1u) % MENU_ITEM_COUNT;
        changed = TRUE;
    }

    if (changed) {
        draw_menu_content();
    } else {
        draw_menu_arrows();
    }

    if ((e_ctx.input & J_A) && !(e_ctx.prev_input & J_A)) {
        e_ctx.next_state = select_game_state(menu_selection); 
        engine_flip_sprite(1, RESET_FLIP_MASK);
    }
}
