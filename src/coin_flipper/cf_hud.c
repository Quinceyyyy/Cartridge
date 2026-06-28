
#pragma bank 255

#include "engine/engine.h"
#include "engine/hud.h"
#include "string.h"

#define HUD_POS_Y 16
#define BAR_POS_Y (HUD_POS_Y - 1)

#define HUD_WIDTH 20
#define HUD_HEIGHT 1
#define HUD_HEART_TILE_ID 121
#define HUD_HP_X 3
#define HUD_SCORE_X 15

static const unsigned char heart_tile[] = {
    0x00,0x00, 0x66,0x66, 0xFF,0xFF, 0xFF,0xFF, 0x7E,0x7E, 0x3C,0x3C, 0x18,0x18, 0x00,0x00,
};

static unsigned char hud_map[HUD_WIDTH * HUD_HEIGHT];
static unsigned char bar_map[HUD_WIDTH];

static unsigned char char_to_tile(unsigned char c)
{
    return (unsigned char)((c - ' ') + font_offset);
}

static void fill_hud_map(void)
{
    memset(bar_map, char_to_tile('-'), sizeof(bar_map));
    memset(hud_map, char_to_tile(' '), sizeof(hud_map));

    hud_map[2] = char_to_tile('x');
    const char *score_label = "SCORE:";
    for (uint8_t i = 0; score_label[i] != '\0'; i++) {
        hud_map[9 + i] = char_to_tile(score_label[i]);
    }
}

void cf_init_hud(void) BANKED
{
    static const unsigned char heart_map[1] = { HUD_HEART_TILE_ID };

    hud_data.hp_x = HUD_HP_X;
    hud_data.hp_y = HUD_POS_Y;
    hud_data.score_x = HUD_SCORE_X;
    hud_data.score_y = HUD_POS_Y;
    hud_data.hud_w = HUD_WIDTH;
    hud_data.hud_h = HUD_HEIGHT;
    hud_data.display_hp = true;

    engine_set_win_data(HUD_HEART_TILE_ID, 1, heart_tile);
    fill_hud_map();
    engine_set_win_tiles(0, BAR_POS_Y, HUD_WIDTH, HUD_HEIGHT, bar_map);
    engine_set_win_tiles(0, HUD_POS_Y, HUD_WIDTH, HUD_HEIGHT, hud_map);
    engine_set_win_tiles(1, HUD_POS_Y, 1, 1, heart_map);

    update_hud_content();
}
