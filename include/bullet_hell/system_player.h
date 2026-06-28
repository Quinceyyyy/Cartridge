#ifndef BULLET_HELL_SYSTEM_PLAYER_H
#define BULLET_HELL_SYSTEM_PLAYER_H

#include <stdint.h>

void init_player(void);
void update_player(void);
uint8_t player_get_x(void);
uint8_t player_get_y(void);
void player_shoot(void);
void player_take_damage(uint8_t dmg);
void player_add_health(uint8_t hp);
void player_apply_rapid_fire(uint8_t duration);
void player_apply_shield(uint8_t duration);
void player_apply_spread(uint8_t duration);

#endif
