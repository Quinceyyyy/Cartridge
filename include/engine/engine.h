
#ifndef ENGINE_H
    #define ENGINE_H

#include <stdint.h>
#include <stdbool.h>

#define SUCCES 0

#define BH_GAME_MASK 0x01
#define FB_GAME_MASK 0x02
#define CF_GAME_MASK 0x04

typedef enum  {
    STATE_MENU,
    STATE_BULLET_HELL,
    STATE_FLAPPY_BIRD,
    STATE_COIN_FLIP,
    STATE_GAME_OVER,
} GameState;

typedef void(*StateFunc)(void) __banked;

typedef struct {
    StateFunc init;
    StateFunc update;
} GameHooks;

typedef struct {
    GameState current_state;
    GameState next_state;
    uint8_t input;
    uint8_t prev_input;
    uint8_t shake_timer;
    uint8_t current_game_mask;
    int8_t shake_x;
    int8_t shake_y;
} EngineContext;

extern EngineContext e_ctx;

void init_system(void);
void init_data_structs(void);
void run_engine(void);

//APIS

void engine_set_sprite_tile(uint8_t id, uint8_t tile_idx);
void engine_move_sprite(uint8_t sprite_id, uint8_t x, uint8_t y);
void engine_hide_sprite(uint8_t id);
void engine_set_sprite_data(uint8_t tile_idx, uint8_t tile_count, const unsigned char *sprite_data);

void engine_update_shake(void);
void engine_set_shake_timer(uint8_t user_timer);

uint8_t engine_flicker_sprites(uint8_t id, uint8_t x, uint8_t y, uint8_t flicker_mask);

void engine_clear_screen(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t tile);
void engine_set_bkg_tiles(uint8_t x, uint8_t y, uint8_t w, uint8_t h, const unsigned char *tile);
void engine_set_win_tiles(uint8_t x, uint8_t y, uint8_t w, uint8_t h, const unsigned char *tile);
void engine_set_win_data(uint8_t first_tile, uint8_t tile_count, const unsigned char *tile_data);

void engine_flip_sprite(uint8_t sprite_id, uint8_t mask);

void engine_set_game_score(uint16_t score, uint8_t game_mask);

void engine_wipe_sram(void);
void engine_write_to_sram(uint8_t game_mask);

void engine_add_score(uint8_t points);
void engine_reset_score(void);


#endif
