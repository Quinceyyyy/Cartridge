#pragma bank 255

#include <stdint.h>

#include "engine/engine.h"
#include "engine/hud.h"

#define HUD_WIDTH 20
#define HUD_HEIGHT 2
#define HUD_HEART_TILE_ID 121
#define HUD_HP_X 2
#define HUD_HP_Y 0
#define HUD_SCORE_X 7
#define HUD_SCORE_Y 1

static const unsigned char heart_tile[] = {
    0x00,0x00, 0x66,0x66, 0xFF,0xFF, 0xFF,0xFF, 0x7E,0x7E, 0x3C,0x3C, 0x18,0x18, 0x00,0x00,
};

static unsigned char hud_map[HUD_WIDTH * HUD_HEIGHT];

static unsigned char char_to_tile(unsigned char c)
{
    return (unsigned char)((c - ' ') + font_offset);
}

static void fill_hud_map(void)
{
    for (uint8_t i = 0; i < (HUD_WIDTH * HUD_HEIGHT); i++) {
        hud_map[i] = char_to_tile(' ');
    }

    hud_map[1] = char_to_tile('x');

    hud_map[HUD_WIDTH + 0] = char_to_tile('S');
    hud_map[HUD_WIDTH + 1] = char_to_tile('C');
    hud_map[HUD_WIDTH + 2] = char_to_tile('O');
    hud_map[HUD_WIDTH + 3] = char_to_tile('R');
    hud_map[HUD_WIDTH + 4] = char_to_tile('E');
    hud_map[HUD_WIDTH + 5] = char_to_tile(':');
}

void bullet_hell_init_hud(void)
{
    static const unsigned char heart_map[1] = { HUD_HEART_TILE_ID };

    hud_data.hp_x = HUD_HP_X;
    hud_data.hp_y = HUD_HP_Y;
    hud_data.score_x = HUD_SCORE_X;
    hud_data.score_y = HUD_SCORE_Y;
    hud_data.hud_w = HUD_WIDTH;
    hud_data.hud_h = HUD_HEIGHT;
    hud_data.display_hp = true;

    engine_set_win_data(HUD_HEART_TILE_ID, 1, heart_tile);
    fill_hud_map();
    engine_set_win_tiles(0, 0, HUD_WIDTH, HUD_HEIGHT, hud_map);
    engine_set_win_tiles(0, 0, 1, 1, heart_map);

    update_hud_content();
}
