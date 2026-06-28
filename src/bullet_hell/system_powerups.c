#pragma bank 255

#include <gb/gb.h>
#include <stdio.h>
#include <rand.h>

#include "engine/engine.h"
#include "bullet_hell/config.h"
#include "bullet_hell/system_powerups.h"
#include "bullet_hell/system_collision.h"

#define GET_POWERUP_SPRITE_ID(i) (SPRITE_POWERUP_OFFSET + (i))


static uint16_t p_x[MAX_POWERUPS];
static uint16_t p_y[MAX_POWERUPS];
static uint8_t  p_flags[MAX_POWERUPS];
static uint8_t  p_lifetime[MAX_POWERUPS];

static uint16_t q_x[MAX_POWERUPS];
static uint16_t q_y[MAX_POWERUPS];
static uint8_t  q_type[MAX_POWERUPS];
static uint8_t  q_timer[MAX_POWERUPS];
static uint8_t  q_flags[MAX_POWERUPS];

static const unsigned char powerup_tiles[] = {
    // 1. LE CŒUR (LIFE) - Silhouette arrondie et pointe
    0x00,0x00, 0x66,0x66, 0xFF,0xFF, 0xFF,0xFF, 0x7E,0x7E, 0x3C,0x3C, 0x18,0x18, 0x00,0x00,

    // 2. LA CANNETTE (SPEED) - Forme rectangulaire avec languette
    0x0C,0x0C, 0x3F,0x3F, 0x21,0x21, 0x2D,0x2D, 0x2D,0x2D, 0x21,0x21, 0x3F,0x3F, 0x00,0x00,

    // 4. LE BOUCLIER (BOMB/SHIELD) - Forme héraldique
    0x00,0x00, 0x7E,0x7E, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0x7E,0x7E, 0x3C,0x3C, 0x18,0x18,

    // 3. L'ÉPÉE (DAMAGE) - Diagonale tranchante
    0x03,0x03, 0x06,0x06, 0x0C,0x0C, 0x18,0x18, 0x30,0x30, 0x60,0x60, 0x40,0x40, 0x80,0x80
};

void powerup_deactivate(uint8_t i)
{
    p_flags[i] = 0;
    p_lifetime[i] = 0;
    engine_hide_sprite(GET_POWERUP_SPRITE_ID(i));
}

void init_powerups(void)
{
    engine_set_sprite_data(TILE_POWERUP_ID, POWER_UP_TYPE_COUNT, powerup_tiles);

    for (uint8_t i = 0; i < MAX_POWERUPS; i++) {
        powerup_deactivate(i);
        q_flags[i] = 0;
        q_timer[i] = 0;
    }
}

void spawn_powerup(uint8_t x, uint8_t y, uint8_t type)
{
    for (uint8_t i = 0; i < MAX_POWERUPS; i++) {
        if (!POWERUP_IS_ACTIVE(p_flags[i])) {
            p_x[i] = fx_from_pixel(x);
            p_y[i] = fx_from_pixel(y);
            p_flags[i] = POWERUP_MAKE_FLAGS(type);
            p_lifetime[i] = 180;
            
            engine_set_sprite_tile(GET_POWERUP_SPRITE_ID(i), TILE_POWERUP_ID + type);
            break;
        }
    }
}

void try_spawn_powerup(uint8_t e_x, uint8_t e_y, uint8_t e_type)
{
    (void)e_type;

    if ((rand() & 0xFF) < 102) {
        spawn_powerup(e_x, e_y, rand() % (POWER_UP_TYPE_COUNT + 1));
    }
}

void try_spawn_powerup_after_delay(uint8_t e_x, uint8_t e_y, uint8_t e_type, uint8_t delay)
{
    for (uint8_t i = 0; i < MAX_POWERUPS; i++) {
        if (q_flags[i]) continue;

        q_x[i] = fx_from_pixel(e_x);
        q_y[i] = fx_from_pixel(e_y);
        q_type[i] = e_type;
        q_timer[i] = delay;
        q_flags[i] = 1;
        break;
    }
}

void update_powerups(void)
{
    for (uint8_t i = 0; i < MAX_POWERUPS; i++) {
        if (!q_flags[i]) continue;

        if (q_timer[i] > 0) {
            q_timer[i]--;
        }

        if (q_timer[i] == 0) {
            q_flags[i] = 0;
            try_spawn_powerup(fx_to_pixel(q_x[i]), fx_to_pixel(q_y[i]), q_type[i]);
        }
    }

    for (uint8_t i = 0; i < MAX_POWERUPS; i++) {
        if (!POWERUP_IS_ACTIVE(p_flags[i])) continue;

        p_lifetime[i]--;
        if (p_lifetime[i] == 0) {
            powerup_deactivate(i);
            continue;
        }

        p_y[i] += FX_CONST(0.15);

        uint8_t sx = fx_to_pixel(p_x[i]);
        uint8_t sy = fx_to_pixel(p_y[i]);

        if (sy < 8 || sy > 160 || sx < 4 || sx > 164) {
            powerup_deactivate(i);
            continue;
        }

        engine_flicker_sprites(GET_POWERUP_SPRITE_ID(i), sx, sy, p_lifetime[i] < 30 ? 2 : 0);
    }
    
    handle_powerup_collisions();
}

uint16_t* powerup_get_x(void)
{
    return p_x;
}

uint16_t* powerup_get_y(void)
{
    return p_y;
}

uint8_t* powerup_get_flags(void)
{
    return p_flags;
}
