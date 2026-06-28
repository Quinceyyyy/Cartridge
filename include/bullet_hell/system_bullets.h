#ifndef BULLET_HELL_SYSTEM_BULLETS_H
#define BULLET_HELL_SYSTEM_BULLETS_H

#include <stdint.h>

#define BULLET_ACTIVE_MASK 0x80
#define BULLET_OWNER_MASK  0x01

#define OWNER_PLAYER 0
#define OWNER_ENEMY  1

#define BULLET_IS_ACTIVE(f) (((f) & BULLET_ACTIVE_MASK) != 0)
#define BULLET_GET_OWNER(f) ((f) & BULLET_OWNER_MASK)
#define BULLET_MAKE_FLAGS(owner) (BULLET_ACTIVE_MASK | ((owner) & BULLET_OWNER_MASK))

void init_bullets(void);
void spawn_bullet(uint8_t x, uint8_t y, int16_t vx, int16_t vy, uint8_t owner);
void update_bullets(void);
void bullets_deactivate(uint8_t i);

uint16_t* bullets_get_x(void);
uint16_t* bullets_get_y(void);
uint8_t* bullets_get_active(void);
int16_t* bullets_get_vy(void);

#endif