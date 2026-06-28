#ifndef BULLET_HELL_SYSTEM_EXPLOSIONS_H
#define BULLET_HELL_SYSTEM_EXPLOSIONS_H

#include <stdint.h>

#define EXPLOSION_ACTIVE_MASK 0x80
#define EXPLOSION_TYPE_MASK   0x7F

#define EXPLOSION_IS_ACTIVE(f) (((f) & EXPLOSION_ACTIVE_MASK) != 0)
#define EXPLOSION_GET_TYPE(f)  ((f) & EXPLOSION_TYPE_MASK)
#define EXPLOSION_MAKE_FLAGS(type) (EXPLOSION_ACTIVE_MASK | ((type) & EXPLOSION_TYPE_MASK))

typedef enum {
    EXPLOSION_TYPE_SMALL,
    EXPLOSION_TYPE_MEDIUM,
    EXPLOSION_TYPE_COUNT,
} ExplosionType;

void init_explosions(void);
void spawn_explosion(uint8_t x, uint8_t y, uint8_t type);
void update_explosions(void);
void explosion_deactivate(uint8_t i);

uint16_t* explosion_get_x(void);
uint16_t* explosion_get_y(void);
uint8_t* explosion_get_flags(void);

#endif
