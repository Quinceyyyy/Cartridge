
#include <gb/gb.h>
#include <gbdk/console.h>
#include <stdint.h>

#include "engine/engine.h"
#include "gb/hardware.h"

#define NEW_ENTRY 0x80
extern const GameHooks STATE_TABLE[];

static void handle_start_btn(void)
{
    if ((e_ctx.input & J_START) && !(e_ctx.prev_input & J_START)) {
        if (e_ctx.current_state != STATE_MENU) {
            e_ctx.next_state = STATE_MENU;
        }
    }
}

static void handle_transitions(void)
{
    wait_vbl_done();
    DISPLAY_OFF;

    fill_bkg_rect(0, 0,32, 32, 0);
    for (uint8_t idx = 0; idx < 40; idx++) {
        move_sprite(idx, 0, 0);
    }

    move_bkg(0, 0);
    move_win(7, 144);

    engine_write_to_sram(e_ctx.current_game_mask);

    e_ctx.current_state = e_ctx.next_state;
    STATE_TABLE[e_ctx.current_state].init();

    DISPLAY_ON;
}

void run_engine(void)
{
    init_data_structs();
    init_system();

    for (;;) {
        e_ctx.prev_input = e_ctx.input;
        e_ctx.input = joypad();

        engine_update_shake();

        handle_start_btn();
        if (e_ctx.next_state != e_ctx.current_state) {
            handle_transitions();
            continue;
        }

        STATE_TABLE[e_ctx.current_state].update();
        wait_vbl_done();
  }
}
