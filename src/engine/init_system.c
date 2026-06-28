
#include <gb/gb.h>
#include <gbdk/font.h>
#include "gb/hardware.h"
#include <stdbool.h> 
#include <stdint.h>
#include <string.h>
#include <rand.h>

#include "engine/engine.h"
#include "engine/user.h"
#include "engine/hud.h"
#include "menu/menu.h"
#include "engine/save.h"

#define SAVE_MAGIC_NUMBER 0x42

// LCDCF_ON: Master Power
// LCDCF_BGON: Background Layer
// LCDCF_WINON: Window Layer
// LCDCF_OBJON: Sprites
// LCDCF_OBJ16: 8x16 sprite mode (optional)

extern const GameHooks STATE_TABLE[];

EngineContext e_ctx;
UserData user_data;
HudData hud_data;
uint8_t font_offset;
MenuData menu_data;

BulletHellEntry bh_entry;
FlappyBirdEntry fb_entry;
CoinFlipperEntry cf_entry;
PersistantData __at(SRAM_ADDR) perst_data;

static void init_sram(void)
{
    ENABLE_RAM;
    SWITCH_RAM(0);

    if (perst_data.save_flag != SAVE_MAGIC_NUMBER) {
        memset(&perst_data, 0, sizeof(perst_data));

        perst_data.save_flag = SAVE_MAGIC_NUMBER;
    }

    DISABLE_RAM;
}

static void init_sys_font(void)
{
    font_t font_spectr;
    font_init();
    font_spectr = font_load(font_spect); // Or font_min lightest font
    font_set(font_spectr);
    font_offset = 0;
}

void init_data_structs(void)
{
    memset(&user_data, 0, sizeof(user_data));
    memset(&hud_data, 0, sizeof(hud_data));
    memset(&e_ctx, 0, sizeof(e_ctx));
    memset(&menu_data, 0, sizeof(menu_data)); 

    e_ctx.next_state = e_ctx.current_state = STATE_MENU;
}

void init_system(void)
{
    DISPLAY_OFF;
    memset((void*)shadow_OAM, 0, 160);

    move_win(7,145);
    init_sys_font();
    // engine_wipe_sram();
    init_sram();
    
    BGP_REG = OBP0_REG = 0xE4; //background palette init srpite 1 pallet
    OBP1_REG = 0xD2; //Sprite palette 1
    initarand(DIV_REG);

    fill_bkg_rect(0, 0, 32, 32, 0);
    fill_win_rect(0, 0, 32, 32, 0); 

    STATE_TABLE[STATE_MENU].init();

    LCDC_REG = LCDCF_ON | LCDCF_BGON | LCDCF_WINON | LCDCF_OBJON;
    DISPLAY_ON;
}
