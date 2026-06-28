#ifndef ENEMY_CONFIG_H
#define ENEMY_CONFIG_H

#include <stdint.h>

typedef void (*MoveFn)(uint16_t* x, uint16_t* y, uint8_t i);
typedef void (*FireFn)(uint8_t i, uint8_t sx, uint8_t sy);

typedef struct {
    MoveFn move;
    FireFn fire;   
    uint8_t reload;
    uint8_t tile;
    uint8_t max_hp;
    uint8_t point;
} EnemyProfile;

typedef enum {
    ENEMY_TYPE_BASIC,
    ENEMY_TYPE_ZIGZAG,
    ENEMY_TYPE_HEAVY,
    ENEMY_TYPE_SNIPER,
    ENEMY_TYPE_BEHIND,
    NB_ENEMY_TYPES
} EnemyTypeID;


void move_linear(uint16_t* x, uint16_t* y, uint8_t i);
void move_zigzag(uint16_t* x, uint16_t* y, uint8_t i);
void move_stalker(uint16_t* x, uint16_t* y, uint8_t i);
void move_pendulum(uint16_t* x, uint16_t* y, uint8_t i);

void fire_single(uint8_t i, uint8_t sx, uint8_t sy);
void fire_triple(uint8_t i, uint8_t sx, uint8_t sy);
void fire_circle(uint8_t i, uint8_t sx, uint8_t sy);
void fire_behind(uint8_t i, uint8_t sx, uint8_t sy);
void fire_sniper(uint8_t i, uint8_t sx, uint8_t sy);

#endif