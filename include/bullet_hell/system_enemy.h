#ifndef SYSTEM_ENEMY_H
#define SYSTEM_ENEMY_H

#include <stdint.h>

#include "enemy_config.h"

#define ENEMY_ACTIVE_MASK 0x80
#define ENEMY_TYPE_MASK   0x7F

#define ENEMY_IS_ACTIVE(f) (((f) & ENEMY_ACTIVE_MASK) != 0)
#define ENEMY_GET_TYPE(f)  ((f) & ENEMY_TYPE_MASK)
#define ENEMY_MAKE_FLAGS(type) (ENEMY_ACTIVE_MASK | ((type) & ENEMY_TYPE_MASK))

void init_enemy(void);
void update_enemies(void);
void spawn_enemy(uint8_t x, uint8_t y, uint8_t type);
void handle_enemy_spawning(void);
void enemy_deactivate(uint8_t i);
void enemy_take_damage(uint8_t i, uint8_t damage);
void set_powerup_spawner(void (*spawner)(uint8_t, uint8_t, uint8_t));

uint16_t* enemy_get_x(void);
uint16_t* enemy_get_y(void);
uint8_t* enemy_get_flags(void);

#endif
