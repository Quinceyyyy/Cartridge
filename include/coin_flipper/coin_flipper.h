
#ifndef COIN_FLIPPER_H
    #define COIN_FLIPPER_H

#include <stdint.h>

#define HEADS            0
#define TAILS            1

#define TITLE_ROW        0
#define PROMPT_ROW       14
#define RESULT_ROW       3
#define WIN_LOSE_ROW     5
#define RETRY_ROW        7

#define COIN_SPRITE_X    80
#define COIN_SPRITE_Y    80
#define COIN_SPRITE_ID   0

#define COIN_TILE_HEADS  0x01
#define COIN_TILE_TAILS  0x02

#define SCORE_LABEL_X    14
#define SCORE_DIGITS_X   14
#define SCORE_ROW        1

#define CF_HP_MAX 5
#define CF_BASE_HP 3
#define CF_HP_MIN 1
#define CF_GUESS_STREAK 3 

typedef enum {
    CF_STATE_SELECTION,
    CF_STATE_REVEAL,
    CF_STATE_INIT,
    CF_STATE_GAME_OVER,
} CoinFlipperState;


void init_cf(void) BANKED;
void run_cf(void) BANKED;
void cf_init_hud(void) BANKED;

void draw_prompts(void);
void set_coin_sprite(uint8_t tile_id, uint8_t x, uint8_t y);
void clear_window_rows(uint8_t start_y, uint8_t count);

void init_coinflipper_player(void);

#endif
