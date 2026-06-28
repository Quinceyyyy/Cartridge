#ifndef BULLET_HELL_MANAGER_COLLISION_H
#define BULLET_HELL_MANAGER_COLLISION_H

#include <stdint.h>

void init_collision_manager(uint16_t* enemy_x, uint16_t* enemy_y, uint8_t* enemy_flags,
                            uint16_t* bullet_x, uint16_t* bullet_y, uint8_t* bullet_active,
                            int16_t* bullet_vy,
                            uint16_t* powerup_x, uint16_t* powerup_y, uint8_t* powerup_flags);
void handle_bullet_collisions(uint8_t i);
void handle_powerup_collisions(void);

#endif