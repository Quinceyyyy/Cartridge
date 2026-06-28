#pragma bank 255

#include <stdint.h>
#include <gb/gb.h>
#include <rand.h>

#include "engine/engine.h"
#include "bullet_hell/config.h"
#include "bullet_hell/system_enemy.h"
#include "bullet_hell/system_bullets.h"
#include "bullet_hell/system_powerups.h"
#include "bullet_hell/system_explosions.h"
#include "bullet_hell/sprite/enemy.h"

#define ENEMY_TILES_PER_TYPE 1
#define ENEMY_TILE_BASE(type) (TILE_ENEMY_ID + ((type) * ENEMY_TILES_PER_TYPE))

#define GET_ENEMY_SPRITE_ID(i) (SPRITE_ENEMY_OFFSET + ((i) * ENEMY_SPRITES_PER_SLOT))

#define NEW_ENEMY_TIMER 2500

static uint16_t e_x[MAX_ENEMIES];
static uint16_t e_y[MAX_ENEMIES];
static uint8_t  e_flags[MAX_ENEMIES];
static uint8_t  e_reload[MAX_ENEMIES];
static uint8_t  e_hp[MAX_ENEMIES];
static uint8_t e_flash[MAX_ENEMIES];

static uint8_t spawn_timer = 0;

static uint16_t difficulty_timer = 0;

static const EnemyProfile PROFILES[] = {
    [ENEMY_TYPE_BASIC]   = { move_linear,  fire_single,    60,  TILE_ENEMY_ID + 1,   1, 5 },
    [ENEMY_TYPE_ZIGZAG]  = { move_zigzag,  fire_triple,    80,  TILE_ENEMY_ID + 3,  2, 10 },
    [ENEMY_TYPE_BEHIND]   = { move_linear,  fire_behind,    90, TILE_ENEMY_ID + 4,   2, 15 },
    [ENEMY_TYPE_HEAVY]   = { move_pendulum,  fire_circle,    100, TILE_ENEMY_ID + 2,   3, 30 },
    [ENEMY_TYPE_SNIPER]   = { move_stalker,  fire_sniper,    130, TILE_ENEMY_ID + 5,   3, 20 },
};

void enemy_deactivate(uint8_t i)
{
    e_flags[i] = 0;
    e_hp[i] = 0;
    e_flash[i] = 0;
    engine_hide_sprite(GET_ENEMY_SPRITE_ID(i));
}

void kill_enemy(uint8_t i)
{
    uint8_t x = fx_to_pixel(e_x[i]);
    uint8_t y = fx_to_pixel(e_y[i]);
    uint8_t type = ENEMY_GET_TYPE(e_flags[i]);

    enemy_deactivate(i);
    spawn_explosion(x, y, EXPLOSION_TYPE_SMALL + (type >> 1));
    try_spawn_powerup_after_delay(x, y, type, EXPLOSION_LIFETIME + 1);
    engine_add_score(PROFILES[type].point);
}

void enemy_take_damage(uint8_t i, uint8_t damage)
{
    if (!ENEMY_IS_ACTIVE(e_flags[i]) || damage == 0) {
        return;
    }

    if (e_hp[i] <= damage) {
        kill_enemy(i);
        return;
    }

    e_hp[i] -= damage;
    e_flash[i] = 6;
}

void init_enemy(void)
{
    difficulty_timer = 0;
    engine_set_sprite_data(TILE_ENEMY_ID, 6, enemy_tiles);

    for (uint8_t i = 0; i < MAX_ENEMIES; i++) {
        enemy_deactivate(i);
    }
}

void update_enemies(void)
{
    handle_enemy_spawning();

    difficulty_timer++;

    for(uint8_t i = 0; i < MAX_ENEMIES; i++) {
        uint8_t f = e_flags[i];
        if (!ENEMY_IS_ACTIVE(f)) continue;

        uint8_t type = ENEMY_GET_TYPE(f);
        const EnemyProfile* p = &PROFILES[type];

        p->move(e_x, e_y, i);

        uint8_t sx = fx_to_pixel(e_x[i]);
        uint8_t sy = fx_to_pixel(e_y[i]);

        if (sy > 168 || sx < 2 || sx > 166) {
            enemy_deactivate(i);
            continue;
        }

        if (e_reload[i] == 0) {
            p->fire(i, sx, sy);
            e_reload[i] = p->reload;
        } else {
            e_reload[i]--;
        }

        if (e_flash[i] > 0) {
            e_flash[i]--;
        }

        uint8_t sprite_id = GET_ENEMY_SPRITE_ID(i);
        uint8_t flicker = e_flash[i] > 0 ? 2 : 0;

        engine_flicker_sprites(sprite_id, sx, sy, flicker);
    }
}

void spawn_enemy(uint8_t x, uint8_t y, uint8_t type)
{
    for(uint8_t i = 0; i < MAX_ENEMIES; i++) {
        if (ENEMY_IS_ACTIVE(e_flags[i])) continue;

        e_x[i] = fx_from_pixel(x);
        e_y[i] = fx_from_pixel(y);
        e_flags[i] = ENEMY_MAKE_FLAGS(type);
        e_reload[i] = 10 + (rand() & 0x1F);
        e_hp[i] = PROFILES[type].max_hp;
        e_flash[i] = 0;

        engine_set_sprite_tile(GET_ENEMY_SPRITE_ID(i), PROFILES[type].tile);
        return;
    }
}

void handle_enemy_spawning(void)
{
    spawn_timer++;
    if (spawn_timer < ENEMY_SPAWN_INTERVAL) return;
    spawn_timer = 0;

    uint8_t pool_size = (uint8_t)(difficulty_timer / NEW_ENEMY_TIMER) + 1;
    if (pool_size > NB_ENEMY_TYPES) pool_size = NB_ENEMY_TYPES;

    uint8_t type = rand() % pool_size;

    uint8_t random_x = (rand() % 140) + 16;
    spawn_enemy(random_x, 0, type);
}

uint16_t* enemy_get_x(void)
{
    return e_x;
}

uint16_t* enemy_get_y(void)
{
    return e_y;
}

uint8_t* enemy_get_flags(void)
{
    return e_flags;
}
