#pragma bank 255

#include <gb/gb.h>
#include <stdio.h>
#include "gbdk/console.h"
#include "flappy_bird/game.h"
#include "flappy_bird/config.h"
#include "flappy_bird/system_bird.h"
#include "flappy_bird/system_pipes.h"
#include "flappy_bird/system_AABB.h"

#include "engine/engine.h"
#include "engine/save.h"

static uint8_t is_game_over = 0;  // 0=playing, >0=game over countdown

static uint8_t check_collisions(void) {
    uint8_t bird_x, bird_y, bird_width, bird_height;
    get_bird_info(&bird_x, &bird_y, &bird_width, &bird_height);

    uint8_t pipe_count = get_active_pipe_count();
    for (uint8_t i = 0; i < pipe_count; i++) {
        uint8_t pipe_x, pipe_gap_top, pipe_gap_bottom;
        get_pipe_info(i, &pipe_x, &pipe_gap_top, &pipe_gap_bottom);

        uint8_t pipe_y, pipe_height;
        uint8_t pipe_width = UNIT_SPRITE_SIZE;

        // Top pipe
        pipe_y = SCREEN_TOP;
        pipe_height = pipe_gap_top - SCREEN_TOP;
        if (check_AABB_collision(bird_x, bird_y, bird_width, bird_height,
                                 pipe_x, pipe_y, pipe_width, pipe_height)) {
            return 1;
        }

        // Bottom pipe
        pipe_y = pipe_gap_bottom;
        pipe_height = SCREEN_BOTTOM - pipe_gap_bottom;
        if (check_AABB_collision(bird_x, bird_y, bird_width, bird_height,
                                 pipe_x, pipe_y, pipe_width, pipe_height)) {
            return 1;
        }
    }

    return 0;
}

void flappy_bird_init_hook(void) __banked {
    init_bird();
    init_pipes();
    is_game_over = 0;
    SHOW_SPRITES;
}

void flappy_bird_update_hook(void) __banked {
    if (is_game_over > 0) {
        is_game_over--;

        gotoxy(5, 8);
        printf("GAME OVER");

        if (is_game_over == 0) {
            flappy_bird_init_hook();
            gotoxy(5, 8);
            printf("         "); // Clear game over message
        }

        render_pipes();
        render_bird();
        return;
    }

    update_bird();
    update_pipes();

    if (check_collisions()) {
        engine_set_game_score(get_score(), FB_GAME_MASK);
        engine_write_to_sram(SAVE_FB_MASK);
        is_game_over = 60;
        set_bird_active(0);
        set_pipes_active(0);
    }

    render_pipes();
    render_bird();

    ///// When HUD is implemented, remove these 2 lines
    gotoxy(0, 0);
    printf("Score: %u  ", get_score());
    ///// Can also remove includes for console.h and stdio.h when HUD is implemented
}
