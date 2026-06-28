
#ifndef HUD_H
    #define HUD_H

#include <stdint.h>
#include <stdbool.h>
#include "asm/types.h"


typedef struct {
    uint8_t hp_x;
    uint8_t hp_y;
    uint8_t score_x;
    uint8_t score_y;
    uint8_t hud_h;
    uint8_t hud_w;
    bool display_hp;
} HudData;

extern HudData hud_data;
extern uint8_t font_offset;

void update_hud_content(void) BANKED;
void set_hud_style(const unsigned char *hud_template, uint8_t w, uint8_t h) BANKED; 
void set_hud_position(uint8_t y_coord) BANKED;
void engine_show_hud(bool visible) BANKED;

void hud_draw_text(uint8_t x, uint8_t y, const char *text);
void hud_draw_bg_text(uint8_t x, uint8_t y, const char *text);

#endif
