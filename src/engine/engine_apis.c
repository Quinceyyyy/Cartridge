
#include <gb/gb.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "engine/engine.h"
#include "engine/save.h"
#include "engine/user.h"

#define GAMEBOY_X_OFFSET 0 //8
#define GAMEBOY_Y_OFFSET 0 //16
#define MAX_AMOUNT_OF_SPRITE_TILES 128
#define TOP_LEFT_SCREEN 7
#define NO_HP_SET -1
#define MAX_SCORE 9999

#define BH_MASK 0x01
#define FB_MASK 0x02
#define CF_MASK 0x04

#define WIPE_FLAG 0x10

void engine_wipe_sram(void)
{
    ENABLE_RAM;
    SWITCH_RAM(0);

    memset(&perst_data, 0, sizeof(perst_data));

    DISABLE_RAM;
}

void engine_write_to_sram(uint8_t game_mask)
{
    ENABLE_RAM;
    SWITCH_RAM(0);
    
    BulletHellEntry *score = NULL;

    if (BH_MASK & game_mask) { score = perst_data.top_scores_bh; } 
    else if (FB_MASK & game_mask) { score = (BulletHellEntry *)perst_data.top_scores_fb; } 
    else if (CF_MASK & game_mask) { score = (BulletHellEntry *)perst_data.top_scores_cf; } 
    else { DISABLE_RAM; }

    if (user_data.hs > score[0].hs) {
        uint8_t hs_pos = 0;
        score[hs_pos].hs = user_data.hs;
        user_data.hs = 0;
    }

    DISABLE_RAM;
}

void engine_set_game_score(uint16_t score, uint8_t game_mask)
{
    if (game_mask & BH_MASK) { user_data.hs = score; }
    if (game_mask & FB_MASK) { user_data.hs = score; }
    if (game_mask & CF_MASK) { user_data.hs = score; }
}

void engine_flip_sprite(uint8_t sprite_id, uint8_t mask)
{
    set_sprite_prop(sprite_id, mask);
}

void engine_set_bkg_tiles(uint8_t x, uint8_t y, uint8_t w, uint8_t h, const unsigned char *tile)
{
    set_bkg_tiles(x, y, w, h, tile);
}

void engine_set_win_tiles(uint8_t x, uint8_t y, uint8_t w, uint8_t h, const unsigned char *tile)
{
    set_win_tiles(x, y, w, h, tile);
}

void engine_set_win_data(uint8_t first_tile, uint8_t tile_count, const unsigned char *tile_data)
{
    set_win_data(first_tile, tile_count, tile_data);
}

void engine_clear_screen(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t tile)
{
    fill_bkg_rect(x, y, w, h, tile);
}

void engine_set_shake_timer(uint8_t user_timer)
{
    e_ctx.shake_timer = user_timer;
}

void engine_update_shake(void)
{
    if (e_ctx.shake_timer > 0) {
        e_ctx.shake_timer--;

        e_ctx.shake_x = (sys_time & 0x01) ? 1 : -1;
        e_ctx.shake_y = (sys_time & 0x02) ? 1 : -1;

        if (e_ctx.shake_timer == 0) {
            e_ctx.shake_x = 0;
            e_ctx.shake_y = 0;
        }
    }
}

uint8_t engine_flicker_sprites(uint8_t id, uint8_t x, uint8_t y, uint8_t flicker_mask)
{
    if (id >= MAX_HARDWARE_SPRITES) {
        return 0;
    }
     
    if (flicker_mask && (sys_time & flicker_mask)) {
        move_sprite(id, 0, 0);
        return 0;
    }

    x = (x + GAMEBOY_X_OFFSET + e_ctx.shake_x);
    y = (y + GAMEBOY_Y_OFFSET + e_ctx.shake_y);
    move_sprite(id, x, y);
    return (1 << 7);
}

void engine_set_sprite_data(uint8_t tile_idx, uint8_t tile_count, const unsigned char* sprite_data)
{
    //128 tiles max for sprites
    if (tile_idx + tile_count > MAX_AMOUNT_OF_SPRITE_TILES) {
        return;
    }

    set_sprite_data(tile_idx, tile_count, sprite_data);
}

void engine_set_sprite_tile(uint8_t id, uint8_t tile_dix)
{
    if (id >= MAX_HARDWARE_SPRITES || tile_dix >= MAX_AMOUNT_OF_SPRITE_TILES) {
        return;
    }

    set_sprite_tile(id, tile_dix);
}

void engine_move_sprite(uint8_t sprite_id, uint8_t x, uint8_t y)
{
    if (sprite_id >= MAX_HARDWARE_SPRITES) {
        return;
    }

    // x = (x + GAMEBOY_X_OFFSET + e_ctx.shake_x); KINDA FUCKS WITH THE PIPE SPWAWN IN FLAPPY BIRD
    // y = (y + GAMEBOY_Y_OFFSET + e_ctx.shake_y); KINDA FUCKS WITH THE PIPE SPWAWN IN FLAPPY BIRD

    move_sprite(sprite_id, x, y);
}

void engine_hide_sprite(uint8_t id)
{
    if (id >= MAX_HARDWARE_SPRITES) {
        return;
    }

    move_sprite(id, 0, 0);
}

void engine_add_score(uint8_t score)
{
    user_data.current_score += score;
    if (user_data.current_score > MAX_SCORE) {
        user_data.current_score = MAX_SCORE;
    }
}

void engine_reset_score(void)
{
    user_data.current_score = 0;
}
