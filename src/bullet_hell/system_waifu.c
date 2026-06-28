#pragma bank 255

#include <gb/gb.h>
#include <string.h>
#include "bullet_hell/system_waifu.h"
#include "bullet_hell/sprite/waifu.h"
#include "engine/engine.h"
#include "engine/hud.h"

#define TILE_WAIFU_ID 80
#define WAIFU_TILES_COUNT 32

#define WAIFU_COLS 4
#define WAIFU_ROWS 8
#define WAIFU_SPRITE_COUNT (WAIFU_COLS * WAIFU_ROWS)
#define WAIFU_SPRITE_START 0

#define SCREEN_WIDTH 160
#define SCREEN_HEIGHT 144
#define WAIFU_WIDTH (WAIFU_COLS * 8)
#define WAIFU_HEIGHT (WAIFU_ROWS * 8)

#define OAM_X_OFFSET 8
#define OAM_Y_OFFSET 16

#define WAIFU_TARGET_X ((SCREEN_WIDTH - WAIFU_WIDTH) + OAM_X_OFFSET)
#define WAIFU_TARGET_Y ((SCREEN_HEIGHT - WAIFU_HEIGHT) + OAM_Y_OFFSET)

#define WAIFU_SLIDE_SPEED 4

#define DIALOGUE_BOX_X 0
#define DIALOGUE_BOX_Y 0
#define DIALOGUE_BOX_W 20
#define DIALOGUE_BOX_H 4

typedef enum {
    WAIFU_STATE_HIDDEN,
    WAIFU_STATE_SLIDING_IN,
    WAIFU_STATE_VISIBLE,
    WAIFU_STATE_SLIDING_OUT,
} WaifuState;

static WaifuState waifu_state = WAIFU_STATE_HIDDEN;
static int16_t waifu_x;
static int16_t waifu_y = WAIFU_TARGET_Y;
static int8_t waifu_slide_dir;

/* Speech */
static const char **waifu_lines = NULL;
static uint8_t waifu_line_count = 0;
static uint8_t waifu_line_index = 0;

/* Dialogue system */
static uint8_t dialogue_enabled = 0;
static uint8_t button_pressed_last = 0;
static unsigned char dialogue_buffer[21];

static void render_waifu_at_x(int16_t base_x)
{
    uint8_t row;
    uint8_t col;

    for (row = 0; row < WAIFU_ROWS; row++) {
        for (col = 0; col < WAIFU_COLS; col++) {
            uint8_t idx = (row * WAIFU_COLS) + col;
            uint8_t sprite_id = WAIFU_SPRITE_START + idx;

            engine_set_sprite_tile(sprite_id, TILE_WAIFU_ID + idx);
            engine_move_sprite(sprite_id, (uint8_t)(base_x + (col << 3)), (uint8_t)waifu_y);
            waifu_y = WAIFU_TARGET_Y + (row << 3);
        }
    }
    waifu_y = WAIFU_TARGET_Y;
}

static void display_dialogue_line(const char *line)
{
    uint8_t len = 0;
    
    while (len < 20 && line[len] != '\0') {
        dialogue_buffer[len] = line[len];
        len++;
    }
    
    while (len < 20) {
        dialogue_buffer[len] = ' ';
        len++;
    }
    
    for (uint8_t i = 0; i < 20; i++) {
        dialogue_buffer[i] = (dialogue_buffer[i] - ' ') + font_offset;
    }
    
    set_win_tiles(DIALOGUE_BOX_X, DIALOGUE_BOX_Y + 1, DIALOGUE_BOX_W, 1, dialogue_buffer);
}

void waifu_dialogue_enable(void)
{
    dialogue_enabled = 1;
    waifu_line_index = 0;
    button_pressed_last = 0;
    engine_show_hud(true);
    
    if (waifu_lines != NULL && waifu_line_count > 0) {
        display_dialogue_line(waifu_lines[0]);
    }
}

void waifu_dialogue_disable(void)
{
    dialogue_enabled = 0;
    
    for (uint8_t i = 0; i < 20; i++) {
        dialogue_buffer[i] = ((' ') - ' ') + font_offset;
    }
    set_win_tiles(DIALOGUE_BOX_X, DIALOGUE_BOX_Y + 1, DIALOGUE_BOX_W, 1, dialogue_buffer);
}

uint8_t waifu_dialogue_finished(void)
{
    return dialogue_enabled == 0 || waifu_line_index >= waifu_line_count;
}

void waifu_dialogue_update(void)
{
    if (!dialogue_enabled) {
        return;
    }
    
    uint8_t button_pressed = (e_ctx.input & (J_A | J_START)) != 0;
    
    if (button_pressed && !button_pressed_last) {
        waifu_line_index++;
        
        if (waifu_line_index < waifu_line_count) {
            display_dialogue_line(waifu_lines[waifu_line_index]);
        } else {
            waifu_dialogue_disable();
        }
    }
    
    button_pressed_last = button_pressed;
}

void waifu_show(const char **lines, uint8_t count, uint8_t slide_from_right)
{
    waifu_lines = lines;
    waifu_line_count = count;
    waifu_line_index = 0;
    engine_set_sprite_data(TILE_WAIFU_ID, WAIFU_TILES_COUNT, waifu_tiles);

    if (slide_from_right) {
        waifu_x = SCREEN_WIDTH + OAM_X_OFFSET;
        waifu_slide_dir = -1;
    } else {
        waifu_x = -WAIFU_WIDTH + OAM_X_OFFSET;
        waifu_slide_dir = 1;
    }

    waifu_state = WAIFU_STATE_SLIDING_IN;
    
    waifu_dialogue_enable();
}

void init_waifu_intro(void)
{
    static const char *intro_lines[] = {
        "They are coming!",
        "AIM to kill them!",
        "DODGE their shots!",
        "It's up to you!"
    };
    waifu_show(intro_lines, 4, 1);
}

void waifu_hide_intro(void)
{
    if (waifu_state != WAIFU_STATE_HIDDEN) {
        waifu_slide_dir = 1;
        waifu_state = WAIFU_STATE_SLIDING_OUT;
        waifu_dialogue_disable();
    }
}

void waifu_update(void)
{
    uint8_t row, col;

    waifu_dialogue_update();

    switch (waifu_state) {
    case WAIFU_STATE_HIDDEN:
        return;
    case WAIFU_STATE_SLIDING_IN:
        waifu_x += waifu_slide_dir * WAIFU_SLIDE_SPEED;
        if ((waifu_slide_dir < 0 && waifu_x <= WAIFU_TARGET_X) || 
            (waifu_slide_dir > 0 && waifu_x >= WAIFU_TARGET_X)) {
            waifu_x = WAIFU_TARGET_X;
            waifu_state = WAIFU_STATE_VISIBLE;
        }
        break;
    case WAIFU_STATE_VISIBLE:
        if (waifu_dialogue_finished()) {
            waifu_slide_dir = 1;
            waifu_state = WAIFU_STATE_SLIDING_OUT;
        }
        break;
    case WAIFU_STATE_SLIDING_OUT:
        waifu_x += waifu_slide_dir * WAIFU_SLIDE_SPEED;
        if (waifu_x >= SCREEN_WIDTH + OAM_X_OFFSET) {
            waifu_state = WAIFU_STATE_HIDDEN;
            for (row = 0; row < WAIFU_ROWS; row++) {
                for (col = 0; col < WAIFU_COLS; col++) {
                    uint8_t idx = (row * WAIFU_COLS) + col;
                    engine_hide_sprite(WAIFU_SPRITE_START + idx);
                }
            }
        }
        break;
    }

    if (waifu_state != WAIFU_STATE_HIDDEN) {
        for (row = 0; row < WAIFU_ROWS; row++) {
            for (col = 0; col < WAIFU_COLS; col++) {
                uint8_t idx = (row * WAIFU_COLS) + col;
                uint8_t sprite_id = WAIFU_SPRITE_START + idx;
                engine_set_sprite_tile(sprite_id, TILE_WAIFU_ID + idx);
                engine_move_sprite(sprite_id, (uint8_t)(waifu_x + (col << 3)), 
                                 (uint8_t)(WAIFU_TARGET_Y + (row << 3)));
            }
        }
    }
}

void update_waifu_intro(void)
{
    waifu_update();
}

bool waifu_intro_finished(void)
{
    return (waifu_state == WAIFU_STATE_HIDDEN);
}

uint8_t waifu_is_active(void)
{
    return (waifu_state != WAIFU_STATE_HIDDEN);
}
