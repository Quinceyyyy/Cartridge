#pragma bank 255

#include <gb/gb.h>

#include "bullet_hell/config.h"
#include "bullet_hell/system_player.h"
#include "bullet_hell/system_bullets.h"
#include "bullet_hell/system_waifu.h"
#include "engine/engine.h"
#include "engine/user.h"
#include "bullet_hell/system_explosions.h"
#include "bullet_hell/game.h"
#include "bullet_hell/sprite/spaceship.h"

static uint8_t px;
static uint8_t py;
static uint8_t last_joy;
static uint8_t shot_pressed;
static uint8_t shoot_cooldown;

static uint8_t life;

static uint8_t invincibility_timer;
static uint8_t rapid_fire_timer;
static uint8_t spread_timer;

void init_player(void)
{
    px = PLAYER_X_START;
    py = PLAYER_Y_START;
    last_joy = 0;
    shot_pressed = 0;
    life = PLAYER_LIVES;
    shoot_cooldown = 0;
    user_data.current_hp = PLAYER_LIVES;
    engine_reset_score();

    invincibility_timer = 0;
    rapid_fire_timer = 0;
    spread_timer = 0;
    engine_set_sprite_data(TILE_PLAYER_ID, 3, spaceship_tiles);
    engine_set_sprite_tile(SPRITE_PLAYER_OFFSET, TILE_PLAYER_ID);
    engine_move_sprite(SPRITE_PLAYER_OFFSET, px, py);
}

static void handle_timers(void)
{
    if (shoot_cooldown > 0) {
        shoot_cooldown--;
    }

    if (invincibility_timer > 0) {
        invincibility_timer--;
    }
    if (rapid_fire_timer > 0) {
        rapid_fire_timer--;
    }
    if (spread_timer > 0) {
        spread_timer--;
    }
}

void update_player(void)
{
    if (life == 0) {
        return;
    }

    uint8_t keys = e_ctx.input;
    uint8_t current_tile = TILE_PLAYER_ID;

    if ((keys & J_UP) && (py > 16)) py--;
    if ((keys & J_DOWN) && (py < 152)) py++;
    if (keys & J_LEFT) {
        if (px > 8) px--;
        current_tile += 1;
    } else if (keys & J_RIGHT) {
        if (px < 160) px++;
        current_tile += 2;
    }

    shot_pressed = (keys & J_A) && !(e_ctx.prev_input & J_A);

    handle_timers();

    engine_set_sprite_tile(SPRITE_PLAYER_OFFSET, current_tile);
    engine_flicker_sprites(SPRITE_PLAYER_OFFSET, px, py, invincibility_timer > 0 ? 2 : 0);

    uint8_t fire_rate = rapid_fire_timer > 0 ? (PLAYER_FIRE_RATE / 2) : PLAYER_FIRE_RATE;

    if (shoot_cooldown == 0) {
        shoot_cooldown = fire_rate;
        if (!waifu_is_active()) {
            player_shoot();
        }
    }
}

void player_take_damage(uint8_t dmg)
{
    if (invincibility_timer > 0) return;

    if (life > dmg) {
        life -= dmg;
        user_data.current_hp = life;
        invincibility_timer = 60;
    } else {
        life = 0;
        user_data.current_hp = 0;
        spawn_explosion(px, py, EXPLOSION_TYPE_MEDIUM);
        engine_hide_sprite(SPRITE_PLAYER_OFFSET);
        bullet_hell_trigger_game_over();
    }
}

uint8_t player_get_x(void)
{
    return px;
}

uint8_t player_get_y(void)
{
    return py;
}

void player_shoot(void)
{
    spawn_bullet(player_get_x(), player_get_y(), 0, BULLET_SPEED_PLAYER, OWNER_PLAYER);

    if (spread_timer > 0) {
        spawn_bullet(player_get_x(), player_get_y(), FX_CONST(-1), BULLET_SPEED_PLAYER, OWNER_PLAYER);
        spawn_bullet(player_get_x(), player_get_y(), FX_CONST(1), BULLET_SPEED_PLAYER, OWNER_PLAYER);
    }
}

void player_add_health(uint8_t hp)
{
    life += hp;
    if (life > MAX_PLAYER_LIVES) {
        life = MAX_PLAYER_LIVES;
    }

    user_data.current_hp = life;
}

void player_apply_rapid_fire(uint8_t duration)
{
    rapid_fire_timer = duration;
}

void player_apply_shield(uint8_t duration)
{
    invincibility_timer = duration;
}

void player_apply_spread(uint8_t duration)
{
    spread_timer = duration;
}
