#include <gb/gb.h>
#include <rand.h>
#include "engine/engine.h"
#include "flappy_bird/config.h"
#include "flappy_bird/system_pipes.h"
#include "engine/game_constants.h"

// Pipe position semantics:
// - pipe_y_positions[i] = gap_bottom (Y coordinate where gap starts, bottom pipe cap renders here)
// - gap_top = gap_bottom - PIPE_GAP_SIZE (where gap ends, top pipe inverted cap renders at gap_top - 8)
// - Top pipe: body tiles from SCREEN_TOP up to (gap_top - 8), then inverted cap at (gap_top - 8)
// - Bottom pipe: normal cap at gap_bottom, body tiles from (gap_bottom + 8) down to SCREEN_BOTTOM

static uint16_t score;
static uint8_t active_pipe_count;
static int16_t pipe_x_positions[MAX_PIPE_NUMBER];
static uint8_t pipe_y_positions[MAX_PIPE_NUMBER];  // Stores gap_bottom for each pipe
static uint8_t pipe_scored[MAX_PIPE_NUMBER];       // Track if bird passed this pipe
static uint8_t pipes_active = 1;

static const unsigned char pipe_8x8[] = {
    // Pipe top (tile 0) - for bottom pipes
    0xff,0xff,0xc1,0xbf,0xe1,0x9f,0xff,0xff,0x72,0x4e,0x72,0x4e,0x72,0x4e,0x62,0x5e,
    // Pipe body (tile 1)
    0x62,0x5e,0x62,0x5e,0x62,0x5e,0x62,0x5e,0x62,0x5e,0x62,0x5e,0x62,0x5e,0x62,0x5e,
    // Inverted pipe top (tile 2) - for top pipes
    0x62,0x5e,0x72,0x4e,0x72,0x4e,0x72,0x4e,0xff,0xff,0xe1,0x9f,0xc1,0xbf,0xff,0xff
};

static uint8_t render_pipe_pair(uint8_t pipe_idx, uint8_t sprite_start_idx) {
    int16_t pipe_x = pipe_x_positions[pipe_idx];

    if (pipe_x < -UNIT_SPRITE_SIZE || pipe_x >= SCREEN_WIDTH) return 0;

    uint8_t gap_top = pipe_y_positions[pipe_idx] - PIPE_GAP_SIZE;
    uint8_t gap_bottom = pipe_y_positions[pipe_idx];
    uint8_t sprite_idx = sprite_start_idx;

    // Top pipe - render inverted cap FIRST (higher priority), then body tiles
    if (gap_top > SCREEN_TOP) {
        engine_set_sprite_tile(sprite_idx, TILE_PIPE_ID + 2);  // Inverted cap
        engine_move_sprite(sprite_idx, pipe_x, gap_top - 8);
        sprite_idx++;
    }
    for (uint8_t y = SCREEN_TOP; y < gap_top - 8; y += 8) {
        engine_set_sprite_tile(sprite_idx, TILE_PIPE_ID + 1);  // Body tile
        engine_move_sprite(sprite_idx, pipe_x, y);
        sprite_idx++;
    }

    // Bottom pipe - render cap first (higher priority), then body tiles
    engine_set_sprite_tile(sprite_idx, TILE_PIPE_ID);  // Normal cap
    engine_move_sprite(sprite_idx, pipe_x, gap_bottom);
    sprite_idx++;
    for (uint8_t y = gap_bottom + 8; y < SCREEN_BOTTOM; y += 8) {
        engine_set_sprite_tile(sprite_idx, TILE_PIPE_ID + 1);  // Body tile
        engine_move_sprite(sprite_idx, pipe_x, y);
        sprite_idx++;
    }

    return sprite_idx - sprite_start_idx;
}

static void add_new_pipe(int16_t x, uint8_t y) {
    if (active_pipe_count < MAX_PIPE_NUMBER) {
        pipe_x_positions[active_pipe_count] = x;
        pipe_y_positions[active_pipe_count] = y;
        pipe_scored[active_pipe_count] = 0;
        active_pipe_count++;
    }
}

static void spawn_new_pipe(void) {
    uint8_t random_gap_y = MIN_GAP_Y + (rand() % (MAX_GAP_Y - MIN_GAP_Y + 1));
    add_new_pipe(SCREEN_WIDTH + 20, random_gap_y);
}

static void check_score_pipes(void) {
    for (uint8_t i = 0; i < active_pipe_count; i++) {
        if (!pipe_scored[i] && pipe_x_positions[i] + UNIT_SPRITE_SIZE < STARTING_BIRD_X) {
            pipe_scored[i] = 1;
            score++;
        }
    }
}

static void remove_pipe(uint8_t pipe_idx) {
    if (pipe_idx >= active_pipe_count) return;

    for (uint8_t i = pipe_idx; i < active_pipe_count - 1; i++) {
        pipe_x_positions[i] = pipe_x_positions[i + 1];
        pipe_y_positions[i] = pipe_y_positions[i + 1];
        pipe_scored[i] = pipe_scored[i + 1];
    }
    active_pipe_count--;
}

void init_pipes(void) {
    initrand(DIV_REG);

    score = 0;
    engine_set_sprite_data(TILE_PIPE_ID, 3, pipe_8x8);

    active_pipe_count = 0;
    pipes_active = 1;
    add_new_pipe(200, 100);
    add_new_pipe(220 + SCREEN_WIDTH / 2, 120);
}

void update_pipes(void) {
    if (!pipes_active || active_pipe_count == 0) return;

    check_score_pipes();

    for (uint8_t i = 0; i < active_pipe_count; i++) {
        pipe_x_positions[i] -= 1;

        if (pipe_x_positions[i] < -UNIT_SPRITE_SIZE) {
            remove_pipe(i);
            spawn_new_pipe();
            i--;
        }
    }
}

void render_pipes(void) {
    uint8_t sprite_idx = 4;  // Start after bird's 4 sprites

    for (uint8_t i = 0; i < active_pipe_count; i++) {
        sprite_idx += render_pipe_pair(i, sprite_idx);
    }

    for (uint8_t i = sprite_idx; i < 40; i++) {
        engine_move_sprite(i, 0, 0);
        engine_hide_sprite(i);
    }
}

uint16_t get_score(void) {
    return score;
}

uint8_t get_active_pipe_count(void) {
    return active_pipe_count;
}

void get_pipe_info(uint8_t pipe_idx, uint8_t* x, uint8_t* gap_top, uint8_t* gap_bottom) {
    if (pipe_idx >= active_pipe_count) return;

    *x = pipe_x_positions[pipe_idx];
    *gap_bottom = pipe_y_positions[pipe_idx];
    *gap_top = pipe_y_positions[pipe_idx] - PIPE_GAP_SIZE;
}

void set_pipes_active(uint8_t active) {
    pipes_active = active;
}