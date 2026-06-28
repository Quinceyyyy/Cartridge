
#include <gb/gb.h>
#include <stdint.h>
#include <stdlib.h>

#include "engine/hud.h"
#include "asm/types.h"
#include "engine/user.h"
#include "stdbool.h"
#include "engine/engine.h"
#include "helpers.h"

#define HUD_BUF_LEN     5
#define TOP_LEFT_SCREEN 7
#define START_POS_X 0
#define START_POS_Y 0

static const unsigned char radix = 10;


void hud_draw_text(uint8_t x, uint8_t y, const char *text)
{
    uint8_t text_len = str_len(text);
    unsigned char vram_buffer[17];

    for (uint8_t i = 0; i < text_len; i++) {
        vram_buffer[i] = (unsigned char)(text[i] - ' ') + font_offset;
    }

    engine_set_win_tiles(x, y, text_len, 1, vram_buffer);
}

void hud_draw_bg_text(uint8_t x, uint8_t y, const char *text)
{
    uint8_t text_len = str_len(text);
    unsigned char vram_buffer[17];

    for (uint8_t i = 0; i < text_len; i++) {
        vram_buffer[i] = (unsigned char)(text[i] - ' ') + font_offset;
    }

    engine_set_bkg_tiles(x, y, text_len, 1, vram_buffer);
}

static void apply_font_offset(unsigned char *dest_buffer, const unsigned char *src_buffer, uint8_t size)
{
    for (uint8_t i = 0; i < size; i++) {
        if (src_buffer == NULL) {
            dest_buffer[i] = (dest_buffer[i] - ' ') + font_offset;
        } else {
            dest_buffer[i] = (src_buffer[i] - ' ') + font_offset;
        }
    }
}

static void fill_spaces(unsigned char *hud_buffer)
{
    for (uint8_t i = 0; i < HUD_BUF_LEN; i++) {
        if (hud_buffer[i] == '\0') {
            for (; i < HUD_BUF_LEN; i++) {
                hud_buffer[i] = ' ';
            }
            return;
        }
    }
}

void update_hud_content(void) BANKED
{
    static uint16_t old_score = 1;
    static uint8_t old_hp = 1;
    if (old_score == user_data.current_score && old_hp == user_data.current_hp) {
        return;
    }

    static unsigned char hud_buffer[6];

    if (old_score != user_data.current_score) {
        uitoa(user_data.current_score, (char *)hud_buffer, radix);
        fill_spaces(hud_buffer);
        apply_font_offset(hud_buffer, NULL, HUD_BUF_LEN);
        set_win_tiles(hud_data.score_x, hud_data.score_y, HUD_BUF_LEN, 1, hud_buffer);
        old_score = user_data.current_score;
    }

    if (hud_data.display_hp && (old_hp != user_data.current_hp)) {
        uitoa(user_data.current_hp, (char *)hud_buffer, radix);
        fill_spaces(hud_buffer);
        apply_font_offset(hud_buffer, NULL, HUD_BUF_LEN);
        set_win_tiles(hud_data.hp_x, hud_data.hp_y, HUD_BUF_LEN, 1, hud_buffer);
        old_hp = user_data.current_hp;
    }
}

void set_hud_style(const unsigned char *hud_template, uint8_t w, uint8_t h) BANKED
{ 
    if (w > 20) {
        w = 20;
    }
    
    if (h > 18) {
        h = 18;
    }

    static unsigned char temp_buffer[40];
    uint16_t total_hud_tiles = w * h;
    if (total_hud_tiles > 40) {
        total_hud_tiles = 40;
    }
    apply_font_offset(temp_buffer, hud_template, total_hud_tiles);

    hud_data.hud_w = w;
    hud_data.hud_h = h;
    set_win_tiles(START_POS_X, START_POS_Y, hud_data.hud_w, hud_data.hud_h, temp_buffer);
}

void set_hud_position(uint8_t y_coord) BANKED
{
    if (y_coord > 144) {
        y_coord = 144;
    }

    move_win(TOP_LEFT_SCREEN, y_coord);
}

void engine_show_hud(bool visible) BANKED
{
    if (visible) {
       set_hud_position(0);
    } else {
        set_hud_position(144);
    }
}

