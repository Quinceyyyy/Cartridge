#ifndef BULLET_HELL_STATES_H
#define BULLET_HELL_STATES_H

#include <stdint.h>

typedef enum {
    BH_STATE_INTRO,
    BH_STATE_PLAYING,
    BH_STATE_GAME_OVER,
} BulletHellState;

void bullet_hell_state_init(void);
void bullet_hell_state_update(void);
BulletHellState bullet_hell_state_current(void);
void bullet_hell_state_set_game_over(void);

#endif
