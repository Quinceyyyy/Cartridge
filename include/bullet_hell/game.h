#ifndef BULLET_HELL_GAME_H
#define BULLET_HELL_GAME_H

#include "asm/types.h"

void run_bullet_hell(void) BANKED;
void init_bullet_hell(void) BANKED;
void bullet_hell_trigger_game_over(void) BANKED;

#endif
