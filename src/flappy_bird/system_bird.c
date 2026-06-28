#include <gb/gb.h>
#include <stdint.h>
#include "flappy_bird/config.h"
#include "flappy_bird/system_bird.h"
#include "engine/engine.h"

// Bird state
static uint8_t bird_x;
static uint16_t bird_y_subpixel;
static int16_t bird_velocity_subpixel;
static uint8_t jump_ready;
static uint8_t bird_active = 1;

static const unsigned char flappy_bird_16x16[] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x01,0x01,0x01,0x7e,0x7f,0x71,0x4e,
    0x00,0x00,0x00,0x00,0x00,0x00,0xf0,0xf0,0xf8,0x08,0xf8,0x28,0xfe,0x2e,0xf2,0x0e,
    0x79,0x66,0x3f,0x30,0x1f,0x18,0x0f,0x0c,0x03,0x03,0x01,0x01,0x02,0x02,0x00,0x00,
    0xfe,0x0e,0xfc,0x04,0xfc,0x04,0xfc,0x04,0xf8,0xf8,0x40,0x40,0x80,0x80,0x00,0x00
};

static void set_all_sprite_tiles(void) {
    engine_set_sprite_tile(0, TILE_PLAYER_ID);
    engine_set_sprite_tile(1, TILE_PLAYER_ID + 1);
    engine_set_sprite_tile(2, TILE_PLAYER_ID + 2);
    engine_set_sprite_tile(3, TILE_PLAYER_ID + 3);
}

static void handle_input(void) {
    uint8_t keys = e_ctx.input;
    if (keys & J_UP) {
        if (jump_ready) {
            bird_velocity_subpixel = JUMP_VELOCITY;
            jump_ready = 0;
        }
    } else {
        jump_ready = 1;
    }
}

static void apply_physics(void) {
    bird_velocity_subpixel += GRAVITY;

    if (bird_velocity_subpixel > MAX_FALL_VELOCITY) {
        bird_velocity_subpixel = MAX_FALL_VELOCITY;
    }
}

static void clamp_to_bounds(void) {
    if (bird_y_subpixel < SCREEN_TOP * SUBPIXEL_SCALE) {
        bird_y_subpixel = SCREEN_TOP * SUBPIXEL_SCALE;
        bird_velocity_subpixel = 0;
    }
    if (bird_y_subpixel > (SCREEN_BOTTOM - BIRD_HEIGHT) * SUBPIXEL_SCALE) {
        bird_y_subpixel = (SCREEN_BOTTOM - BIRD_HEIGHT) * SUBPIXEL_SCALE;
        bird_velocity_subpixel = 0;
    }
}

void init_bird(void) {
    bird_x = STARTING_BIRD_X;
    bird_y_subpixel = STARTING_BIRD_Y * SUBPIXEL_SCALE;
    bird_velocity_subpixel = 0;
    jump_ready = 1;
    bird_active = 1;

    engine_set_sprite_data(TILE_PLAYER_ID, 4, flappy_bird_16x16);
    set_all_sprite_tiles();
    render_bird();
}

void update_bird(void) {
    if (!bird_active) return;

    handle_input();
    apply_physics();

    bird_y_subpixel += bird_velocity_subpixel;

    clamp_to_bounds();
}

void render_bird(void) {
    uint8_t bird_y = bird_y_subpixel / SUBPIXEL_SCALE;

    engine_move_sprite(0, bird_x, bird_y);
    engine_move_sprite(1, bird_x + UNIT_SPRITE_SIZE, bird_y);
    engine_move_sprite(2, bird_x, bird_y + UNIT_SPRITE_SIZE);
    engine_move_sprite(3, bird_x + UNIT_SPRITE_SIZE, bird_y + UNIT_SPRITE_SIZE);
}

void get_bird_info(uint8_t* x, uint8_t* y, uint8_t* width, uint8_t* height) {
    *x = bird_x;
    *y = bird_y_subpixel / SUBPIXEL_SCALE;
    *width = BIRD_WIDTH;
    *height = BIRD_HEIGHT;
}

void set_bird_active(uint8_t active) {
    bird_active = active;
}