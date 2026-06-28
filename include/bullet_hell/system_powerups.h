#ifndef SYSTEM_POWERUPS_H
#define SYSTEM_POWERUPS_H

#include <stdint.h>

#define POWERUP_ACTIVE_MASK 0x80
#define POWERUP_TYPE_MASK   0x7F

#define POWERUP_IS_ACTIVE(f) (((f) & POWERUP_ACTIVE_MASK) != 0)
#define POWERUP_GET_TYPE(f)  ((f) & POWERUP_TYPE_MASK)
#define POWERUP_MAKE_FLAGS(type) (POWERUP_ACTIVE_MASK | ((type) & POWERUP_TYPE_MASK))

typedef enum {
    POWERUP_TYPE_HEALTH,
    POWERUP_TYPE_RAPID_FIRE,
    POWERUP_TYPE_SHIELD,
    POWERUP_TYPE_SPREAD,
    POWER_UP_TYPE_COUNT,
} PowerupType;

void init_powerups(void);
void spawn_powerup(uint8_t x, uint8_t y, uint8_t type);
void try_spawn_powerup(uint8_t e_x, uint8_t e_y, uint8_t e_type);
void try_spawn_powerup_after_delay(uint8_t e_x, uint8_t e_y, uint8_t e_type, uint8_t delay);
void update_powerups(void);
void powerup_deactivate(uint8_t i);

uint16_t* powerup_get_x(void);
uint16_t* powerup_get_y(void);
uint8_t* powerup_get_flags(void);

#endif
