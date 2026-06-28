
Use __banked on your game function prototype
Ex:

header file for game1.h:

void game1(void) __banked

game1.c:

#pragma bank 255 --> lets the compiler auto sets the code into a free bank (never bank 0)

void game1(void) __banked
{
    GAME STUFF
}

Exemple of main:

#include <gb/gb.h>
#include "game1.h"
#include "game2.h"

void main(void) {
    // Engine Initialization (Bank 0)
    display_off();
    
    while(1) {
        // Simple state machine
        if (check_start_game_1()) {
            game1(); // The compiler automatically swaps to the right bank!
        }
    }
}
