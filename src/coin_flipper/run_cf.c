
#pragma bank 255

#include <gb/gb.h>
#include <stdint.h>

#include "engine/engine.h"
#include "engine/hud.h"
#include "engine/user.h"
#include "engine/save.h"
#include "coin_flipper/coin_flipper.h"

static uint8_t game_state;

static uint8_t coin_flip;
static uint8_t player_guess;
static uint8_t correct_guesses;


void init_coinflipper_player(void)
{
    user_data.current_hp = CF_BASE_HP;
    coin_flip = 0;
    player_guess = 0;
    correct_guesses = 0;
    game_state = CF_STATE_SELECTION;
}

static void game_over_init(void)
{
    user_data.current_hp = 0;

    engine_set_game_score(user_data.current_score, CF_GAME_MASK);
    engine_write_to_sram(SAVE_CF_MASK);

    set_coin_sprite(COIN_TILE_HEADS, 0, 0);
    clear_window_rows(0, 18);

    hud_draw_text(5, WIN_LOSE_ROW, "GAME OVER");
    hud_draw_text(2, RETRY_ROW, "PRESS A TO REPLAY");
}

static void draw_result(void)
{
    clear_window_rows(RESULT_ROW, 3);

    coin_flip == HEADS ? hud_draw_text(3, RESULT_ROW, "RESULT: HEADS") : hud_draw_text(3, RESULT_ROW, "RESULT: TAILS");
    coin_flip == player_guess ? hud_draw_text(6, WIN_LOSE_ROW, "YOU WIN") : hud_draw_text(6, WIN_LOSE_ROW, "YOU LOSE");

    hud_draw_text(3, RETRY_ROW, "A/B TO RETRY");
}

static void do_flip(void)
{
    coin_flip = sys_time & 0x01;

    set_coin_sprite(coin_flip == HEADS ? COIN_TILE_HEADS : COIN_TILE_TAILS, COIN_SPRITE_X, COIN_SPRITE_Y);

    if (coin_flip == player_guess) { 
        engine_add_score(3); 
        correct_guesses++;
        draw_result();
        update_hud_content();
        game_state = CF_STATE_REVEAL;
    } else {
        if (user_data.current_hp > 0) { user_data.current_hp--; }
        correct_guesses = 0;

        if (user_data.current_hp <= 0) {
            game_state = CF_STATE_GAME_OVER;
            game_over_init();
        } else {
            draw_result();
            update_hud_content();
            game_state = CF_STATE_REVEAL;
        }
    }
}

static void reset_round(void)
{
    game_state = CF_STATE_SELECTION;
    if (correct_guesses >= CF_GUESS_STREAK) {
        user_data.current_hp++;
        correct_guesses = 0;
    }

    set_coin_sprite(COIN_TILE_HEADS, 0, 0);
    clear_window_rows(RESULT_ROW, 4);
    draw_prompts();
    update_hud_content();
}

static void selection_update(uint8_t pressed)
{
    if (pressed & J_A) { 
        player_guess = HEADS;
        do_flip();
    } else if (pressed & J_B) { 
        player_guess = TAILS; 
        do_flip();
    }
}

static void reveal_update(uint8_t pressed)
{
    if (pressed & (J_A | J_B)) { reset_round(); }
}

static void game_over_update(uint8_t pressed)
{
    if (pressed & J_A) {
        init_cf();
    }
}

void run_cf(void) BANKED
{
    uint8_t pressed = e_ctx.input & ~e_ctx.prev_input;

    switch (game_state) {
        case CF_STATE_SELECTION:
            selection_update(pressed);
            break; 
        case CF_STATE_REVEAL:
            reveal_update(pressed);
            break;
        case CF_STATE_GAME_OVER:
            game_over_update(pressed);
            break;
    }
}
