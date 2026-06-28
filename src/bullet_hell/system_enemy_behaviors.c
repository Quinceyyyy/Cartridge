#pragma bank 255

#include <gb/gb.h>

#include "bullet_hell/config.h"
#include "bullet_hell/enemy_config.h"
#include "bullet_hell/system_bullets.h"
#include "bullet_hell/system_player.h"

void move_linear(uint16_t* x, uint16_t* y, uint8_t i)
{
    (void)x;

    y[i] = fx_pos_add_vel(y[i], FX_CONST(0.6));
}

void move_zigzag(uint16_t* x, uint16_t* y, uint8_t i)
{
    y[i] = fx_pos_add_vel(y[i], FX_CONST(0.4));
    x[i] = fx_pos_add_vel(x[i], (sys_time & 0x10) ? FX_CONST(1) : FX_CONST(-1));
}

void move_stalker(uint16_t* x, uint16_t* y, uint8_t i)
{
    uint8_t target_y = player_get_y() - 50;

    if (fx_to_pixel(y[i]) < target_y) {
        y[i] = fx_pos_add_vel(y[i], FX_CONST(0.6));
    } else if (fx_to_pixel(y[i]) > target_y + 5) {
        y[i] = fx_pos_add_vel(y[i], FX_CONST(-0.4));
    }

    x[i] = fx_pos_add_vel(x[i], (sys_time & 0x20) ? FX_CONST(0.4) : FX_CONST(-0.4));
}

void move_pendulum(uint16_t* x, uint16_t* y, uint8_t i)
{
    y[i] = fx_pos_add_vel(y[i], FX_CONST(0.4));
    
    int16_t swing = fx_from_cos(sys_time << 1);
    x[i] = fx_pos_add_vel(x[i], fx_mul(swing, FX_CONST(1.2)));
}

void fire_single(uint8_t i, uint8_t sx, uint8_t sy)
{
    (void)i;

    spawn_bullet(sx, sy, 0, FX_CONST(2), OWNER_ENEMY);
}

void fire_triple(uint8_t i, uint8_t sx, uint8_t sy)
{
    (void)i;

    spawn_bullet(sx, sy, FX_CONST(-0.7), FX_CONST(1.2), OWNER_ENEMY);
    spawn_bullet(sx, sy, 0,              FX_CONST(1.2), OWNER_ENEMY);
    spawn_bullet(sx, sy, FX_CONST(0.7),  FX_CONST(1.2), OWNER_ENEMY);
}

void fire_circle(uint8_t i, uint8_t sx, uint8_t sy)
{
    (void)i;

    for (uint16_t angle = 0; angle < 360; angle += 60) {
        int16_t vx = fx_mul(fx_from_sin(angle), FX_CONST(1.2));
        int16_t vy = fx_mul(fx_from_cos(angle), FX_CONST(1.2));
        spawn_bullet(sx, sy, vx, vy, OWNER_ENEMY);
    }
}

void fire_behind(uint8_t i, uint8_t sx, uint8_t sy)
{
    (void)i;

    spawn_bullet(sx, sy, FX_CONST(-0.7), FX_CONST(-1.2), OWNER_ENEMY);
    spawn_bullet(sx, sy, 0,              FX_CONST(-1.2), OWNER_ENEMY);
    spawn_bullet(sx, sy, FX_CONST(0.7),  FX_CONST(-1.2), OWNER_ENEMY);

    spawn_bullet(sx, sy, 0, FX_CONST(1.5), OWNER_ENEMY);
}

void fire_sniper(uint8_t i, uint8_t sx, uint8_t sy)
{
    (void)i;

    uint8_t player_x = player_get_x();
    uint8_t player_y = player_get_y();
    
    int16_t dx = (int16_t)player_x - (int16_t)sx;
    int16_t dy = (int16_t)player_y - (int16_t)sy;
    
    int16_t abs_dx = dx < 0 ? -dx : dx;
    int16_t abs_dy = dy < 0 ? -dy : dy;
    int16_t magnitude = (abs_dx > abs_dy) ? abs_dx : abs_dy;

    if (magnitude == 0) magnitude = 1;

    int16_t vx = (dx * FX_CONST(2.5)) / magnitude;
    int16_t vy = (dy * FX_CONST(2.5)) / magnitude;
    
    spawn_bullet(sx, sy, vx, vy, OWNER_ENEMY);
}
