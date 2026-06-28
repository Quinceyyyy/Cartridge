#include "engine/save.h"
#include "engine/user.h"
#pragma bank 255

#include <gb/gb.h>

#include "engine/engine.h"
#include "engine/hud.h"
#include "bullet_hell/bullet_hell_states.h"
#include "bullet_hell/config.h"
#include "bullet_hell/game.h"
#include "bullet_hell/system_bullets.h"
#include "bullet_hell/system_player.h"
#include "bullet_hell/system_enemy.h"
#include "bullet_hell/system_powerups.h"
#include "bullet_hell/system_explosions.h"
#include "bullet_hell/system_collision.h"
#include "bullet_hell/system_waifu.h"
#include "bullet_hell/system_hud.h"

static BulletHellState current_state = BH_STATE_INTRO;

/* Game over resources */
#define BLACK_TILE_ID 120
#define WINDOW_COLS 20
#define WINDOW_ROWS 18
#define GAME_OVER_TEXT_X 5
#define GAME_OVER_TEXT_Y 8

static const unsigned char black_tile[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

static const char *game_over_dialogue[] = {
    "Press A to retry!",
};

static unsigned char game_over_text[9];
static unsigned char window_black[WINDOW_COLS * WINDOW_ROWS];
static uint8_t fade_rows = 0;
static uint8_t title_drawn = 0;
static uint8_t dialogue_started = 0;

static void intro_init(void)
{
    engine_clear_screen(0, 0, 20, 18, 0);
    engine_show_hud(false);
    init_waifu_intro();
    init_player();
    init_bullets();
    init_powerups();
    init_explosions();
    init_enemy();

    init_collision_manager(enemy_get_x(), enemy_get_y(), enemy_get_flags(),
                           bullets_get_x(), bullets_get_y(), bullets_get_active(),
                           bullets_get_vy(),
                           powerup_get_x(), powerup_get_y(), powerup_get_flags());
}

static void intro_update(void)
{
    update_waifu_intro();
    if (waifu_intro_finished()) {
        waifu_hide_intro();
        bullet_hell_init_hud();
        engine_show_hud(true);
        current_state = BH_STATE_PLAYING;
    }
    update_player();
}

static void playing_update(void)
{
    update_player();
    if (!waifu_is_active()) {
        update_enemies();
        update_bullets();
    }
    update_powerups();
    update_explosions();
    update_hud_content();
}

static void game_over_draw_centered_text(void)
{
    const char *text = "GAME OVER";

    for (uint8_t i = 0; i < 9; i++) {
        game_over_text[i] = (text[i] - ' ') + font_offset;
    }

    set_win_tiles(GAME_OVER_TEXT_X, GAME_OVER_TEXT_Y, 9, 1, game_over_text);
}

static void game_over_init(void)
{
    engine_show_hud(true);
    set_bkg_data(BLACK_TILE_ID, 1, black_tile);

    for (uint16_t i = 0; i < (WINDOW_COLS * WINDOW_ROWS); i++) {
        window_black[i] = BLACK_TILE_ID;
    }

    fade_rows = 0;
    title_drawn = 0;
    dialogue_started = 0;
}

static void game_over_update(void)
{
    engine_set_game_score(user_data.current_score, BH_GAME_MASK);
    engine_write_to_sram(SAVE_BH_MASK);

    uint8_t rows_to_fill = 2;

    if (fade_rows < 18) {
        if (fade_rows + rows_to_fill > 18) {
            rows_to_fill = 18 - fade_rows;
        }

        engine_clear_screen(0, fade_rows, 20, rows_to_fill, BLACK_TILE_ID);
        fade_rows += rows_to_fill;
    }

    if (!title_drawn && fade_rows >= 18) {
        set_win_tiles(0, 0, WINDOW_COLS, WINDOW_ROWS, window_black);
        game_over_draw_centered_text();
        waifu_show(game_over_dialogue, 1, 1);
        dialogue_started = 1;
        title_drawn = 1;
    }

    if (dialogue_started) {
        waifu_update();
    }

    if ((e_ctx.input & J_A) && !(e_ctx.prev_input & J_A) && title_drawn) {
        current_state = BH_STATE_INTRO;
        intro_init();
    }
}

void bullet_hell_state_init(void)
{
    current_state = BH_STATE_INTRO;
    intro_init();
}

void bullet_hell_state_update(void)
{
    switch (current_state) {
    case BH_STATE_INTRO:
        intro_update();
        break;
    case BH_STATE_PLAYING:
        playing_update();
        break;
    case BH_STATE_GAME_OVER:
        game_over_update();
        break;
    }
}

BulletHellState bullet_hell_state_current(void)
{
    return current_state;
}

void bullet_hell_state_set_game_over(void)
{
    if (current_state != BH_STATE_GAME_OVER) {
        current_state = BH_STATE_GAME_OVER;
        game_over_init();
    }
}
