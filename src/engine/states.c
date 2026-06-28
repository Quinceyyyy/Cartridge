
#include "engine/engine.h"
#include "bullet_hell/game.h"
#include "flappy_bird/game.h"
#include "coin_flipper/coin_flipper.h"
#include "menu/menu.h"

const GameHooks STATE_TABLE[] = {
    [STATE_MENU] = { .init = init_menu, .update = update_menu},
    [STATE_BULLET_HELL] = { .init = init_bullet_hell, .update = run_bullet_hell},
    [STATE_FLAPPY_BIRD] = { .init = flappy_bird_init_hook, .update = flappy_bird_update_hook},
    [STATE_COIN_FLIP] = { .init = init_cf, .update = run_cf},
};
