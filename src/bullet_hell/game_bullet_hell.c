#pragma bank 255

#include <gb/gb.h>

#include "bullet_hell/game.h"
#include "bullet_hell/bullet_hell_states.h"

void init_bullet_hell(void) BANKED
{
    bullet_hell_state_init();
}

void run_bullet_hell(void) BANKED
{
    bullet_hell_state_update();
}

void bullet_hell_trigger_game_over(void) BANKED
{
    bullet_hell_state_set_game_over();
}
