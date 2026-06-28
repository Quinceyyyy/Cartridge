#pragma bank 255

#include <gb/gb.h>

#include "engine/engine.h"
#include "bullet_hell/config.h"
#include "bullet_hell/system_collision.h"
#include "bullet_hell/system_bullets.h"
#include "bullet_hell/system_enemy.h"
#include "bullet_hell/system_player.h"
#include "bullet_hell/system_powerups.h"

#define PLAYER_HITBOX_SIZE 4
#define ENEMY_HITBOX_SIZE  8
#define POWERUP_HITBOX_SIZE 6

static uint16_t* g_enemy_x;
static uint16_t* g_enemy_y;
static uint8_t* g_enemy_flags;

static uint16_t* g_bullet_x;
static uint16_t* g_bullet_y;
static uint8_t* g_bullet_active;
static int16_t* g_bullet_vy;

static uint16_t* g_powerup_x;
static uint16_t* g_powerup_y;
static uint8_t* g_powerup_flags;

static inline uint8_t check_aabb(uint8_t ax, uint8_t ay, uint8_t bx, uint8_t by, uint8_t hitbox_size)
{
    return (ax < (uint8_t)(bx + hitbox_size)) &&
           (bx < (uint8_t)(ax + hitbox_size)) &&
           (ay < (uint8_t)(by + hitbox_size)) &&
           (by < (uint8_t)(ay + hitbox_size));
}

void init_collision_manager(uint16_t* enemy_x, uint16_t* enemy_y, uint8_t* enemy_flags,
                            uint16_t* bullet_x, uint16_t* bullet_y, uint8_t* bullet_active,
                            int16_t* bullet_vy,
                            uint16_t* powerup_x, uint16_t* powerup_y, uint8_t* powerup_flags)
{
    g_enemy_x = enemy_x;
    g_enemy_y = enemy_y;
    g_enemy_flags = enemy_flags;

    g_bullet_x = bullet_x;
    g_bullet_y = bullet_y;
    g_bullet_active = bullet_active;
    g_bullet_vy = bullet_vy;

    g_powerup_x = powerup_x;
    g_powerup_y = powerup_y;
    g_powerup_flags = powerup_flags;
}

void handle_bullet_collisions(uint8_t i)
{
    uint8_t px = player_get_x();
    uint8_t py = player_get_y();
    (void)g_bullet_vy;

    uint8_t bflags = g_bullet_active[i];

    uint8_t bx = fx_to_pixel(g_bullet_x[i]);
    uint8_t by = fx_to_pixel(g_bullet_y[i]);

    if (BULLET_GET_OWNER(bflags) == OWNER_PLAYER) {
        for (uint8_t ei = 0; ei < MAX_ENEMIES; ei++) {
            if (!ENEMY_IS_ACTIVE(g_enemy_flags[ei])) continue;

            if (check_aabb(bx, by,
                            fx_to_pixel(g_enemy_x[ei]), fx_to_pixel(g_enemy_y[ei]),
                            ENEMY_HITBOX_SIZE)) {
                bullets_deactivate(i);
                enemy_take_damage(ei, 1);
                break;
            }
        }
    } else {
        if (check_aabb(bx, by, px, py, PLAYER_HITBOX_SIZE)) {
            bullets_deactivate(i);
            player_take_damage(1);
        }
    }
}

void handle_powerup_collisions(void)
{
    uint8_t px = player_get_x();
    uint8_t py = player_get_y();

    for (uint8_t i = 0; i < MAX_POWERUPS; i++) {
        if (!POWERUP_IS_ACTIVE(g_powerup_flags[i])) continue;

        uint8_t ppx = fx_to_pixel(g_powerup_x[i]);
        uint8_t ppy = fx_to_pixel(g_powerup_y[i]);

        if (check_aabb(px, py, ppx, ppy, POWERUP_HITBOX_SIZE)) {
            uint8_t type = POWERUP_GET_TYPE(g_powerup_flags[i]);
            
            switch (type) {
                case POWERUP_TYPE_HEALTH:
                    player_add_health(1);
                    break;
                case POWERUP_TYPE_RAPID_FIRE:
                    player_apply_rapid_fire(140);
                    break;
                case POWERUP_TYPE_SHIELD:
                    player_apply_shield(250);
                    break;
                case POWERUP_TYPE_SPREAD:
                    player_apply_spread(200);
                    break;
            }
            
            powerup_deactivate(i);
        }
    }
}

