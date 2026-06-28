
#ifndef MENU_MENU_H
    #define MENU_MENU_H

#include <stdint.h>
#include "engine/user.h"

#define MENU_ITEM_COUNT 3
#define CAROUSEL_Y 6
#define TITLE_X 4

typedef struct {
    char game_title[16];
    uint16_t high_score;
    uint8_t game_thumbnail;
    uint8_t game_id;
} MenuData;

extern MenuData menu_data;

void init_menu(void) BANKED;
void update_menu(void) BANKED;

#endif
