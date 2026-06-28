#include "engine/engine.h"
#pragma bank 255

#include <gb/gb.h>

#include "engine/engine.h"
#include "bullet_hell/config.h"
#include "bullet_hell/system_bullets.h"
#include "bullet_hell/system_collision.h"

#define GET_BULLET_SPRITE_ID(i) (SPRITE_BULLET_OFFSET + ((i) >> 1))

const unsigned char bullet_tiles[] = {
    0x00, 0x00, 0x00,0x00, 0x00,0x00, 0x18,0x18, 0x3C,0x3C, 0x3C,0x3C, 0x18,0x18, 0x00,0x00
};

static uint16_t b_x[MAX_BULLETS];
static uint16_t b_y[MAX_BULLETS];
static int16_t  b_vx[MAX_BULLETS];
static int16_t  b_vy[MAX_BULLETS];
static uint8_t  b_flags[MAX_BULLETS];

void bullets_deactivate(uint8_t i)
{
    b_flags[i] = 0;

    uint8_t other_i = i ^ 1; 
    if (!BULLET_IS_ACTIVE(b_flags[other_i])) {
        engine_hide_sprite(GET_BULLET_SPRITE_ID(i));
    }
}

void init_bullets(void)
{
    for (uint8_t i = 0; i < MAX_BULLETS; i++) {
        bullets_deactivate(i);
    }

    engine_set_sprite_data(TILE_BULLET_ID, 1, bullet_tiles);
}

void spawn_bullet(uint8_t x, uint8_t y, int16_t vx, int16_t vy, uint8_t owner) {
    for(uint8_t i = 0; i < MAX_BULLETS; i++) {
        if (!BULLET_IS_ACTIVE(b_flags[i])) {
            b_x[i] = fx_from_pixel(x);
            b_y[i] = fx_from_pixel(y);
            b_vx[i] = vx;
            b_vy[i] = vy;
            
            b_flags[i] = BULLET_MAKE_FLAGS(owner);
            
            engine_set_sprite_tile(GET_BULLET_SPRITE_ID(i), TILE_BULLET_ID);
            break;
        }
    }
}

void update_bullets(void)
{
    uint8_t toggle = sys_time & 1;

    for(uint8_t i = 0; i < MAX_BULLETS; i++) {
        if (!BULLET_IS_ACTIVE(b_flags[i])) continue;

        if ((i & 1) == toggle) {
            b_x[i] += (b_vx[i] << 1); 
            b_y[i] += (b_vy[i] << 1);

            uint8_t sx = fx_to_pixel(b_x[i]);
            uint8_t sy = fx_to_pixel(b_y[i]);

            if (sy < 8 || sy > 160 || sx < 4 || sx > 164) {
                bullets_deactivate(i);
                continue;
            }

            engine_move_sprite(GET_BULLET_SPRITE_ID(i), sx, sy);

            handle_bullet_collisions(i);
        }
    }
}

uint16_t* bullets_get_x(void)
{
    return b_x;
}

uint16_t* bullets_get_y(void)
{
    return b_y;
}

uint8_t* bullets_get_active(void)
{
    return b_flags;
}

int16_t* bullets_get_vy(void)
{
    return b_vy;
}
