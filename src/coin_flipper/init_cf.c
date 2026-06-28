
#pragma bank 255

#include <gb/gb.h>
#include <stdint.h>
#include <string.h>

#include "engine/engine.h"
#include "engine/hud.h"
#include "coin_flipper/coin_flipper.h"

static const unsigned char coin_sprite_tiles[] = {
    // HEADS tile
    0x3C, 0x00,
    0x7E, 0x00,
    0xFF, 0x00,
    0xFF, 0x00,
    0xFF, 0x00,
    0xFF, 0x00,
    0x7E, 0x00,
    0x3C, 0x00,
    // TAILS tile
    0x3C, 0x00,
    0x7E, 0x00,
    0xFF, 0x00,
    0xE7, 0x00,
    0xC3, 0x00,
    0xE7, 0x00,
    0xFF, 0x00,
    0x7E, 0x00,
};

void clear_window_rows(uint8_t start_y, uint8_t count)
{
    unsigned char blank[20];
    memset(blank, 0, sizeof(blank));
    for (uint8_t i = 0; i < count; i++) { engine_set_win_tiles(0, start_y + i, 20, 1, blank); }
}

void set_coin_sprite(uint8_t tile_id, uint8_t x, uint8_t y)
{
    engine_set_sprite_tile(COIN_SPRITE_ID, tile_id);
    engine_move_sprite(COIN_SPRITE_ID, x, y);
}

void draw_prompts(void)
{
    hud_draw_text(1, PROMPT_ROW, "A:HEADS   B:TAILS");
}

void init_cf(void) BANKED
{ 
    engine_clear_screen(0, 0, 20, 18, 0);
    engine_reset_score();

    cf_init_hud();
    init_coinflipper_player();
    draw_prompts();

    engine_set_sprite_data(COIN_TILE_HEADS, 2, coin_sprite_tiles);
    set_coin_sprite(COIN_TILE_HEADS, COIN_SPRITE_X, COIN_SPRITE_Y);
}
