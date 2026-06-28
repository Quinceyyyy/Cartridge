

# Engine

## Run Engine

Handles main hardware logic and processes user input.

-   `init_system()`  
    Sets up the hardware registers.
-   `init_data_structs()`  
    Initializes all structs used: `e_ctx`, `user_data`, and `hud_data`.
-   `handle_start_btn()`  
    Allows the user to press start to return to the game menu.
-   `handle_transition()`  
    Manages transitions between games or back to the menu.
-   `wait_vbl_done()`  
    GBDK-2020 function that updates everything at the hardware level.

----------

## Engine APIs

Wrappers over GBDK-2020 functions:

-   `engine_move_sprite(uint8 sprite_idx, uint8 x, uint8 y)`  
    Wrapper for `move_sprite`.
-   `engine_set_sprite_tile(uint8 sprite_idx, uint8 tile_count)`  
    Wrapper for `set_sprite_tile`.
-   `engine_set_sprite_data(uint8 tile_idx, uint8 tile_count, const unsigned char *sprite_data)`  
    Wrapper for `set_sprite_data`.
-   `engine_hide_sprite(uint8 id)`  
    Wrapper for `hide_sprite`.
-   `engine_flicker_sprites(uint8 id, uint8 x, uint8 y, uint8 flicker_mask)`  
    Used to avoid rendering too many sprites at once.
-   `engine_update_shake(void)`  
    Applies a shake effect to sprites.
-   `engine_shake_timer`  
    Controls how long (in frames) the shake effect lasts.

> Most of these functions are self-explanatory.

**TODO:** Test if HUD APIs work.

## `engine.h`

Contains:

-   State definitions
-   `EngineContext` struct
-   Declarations for all engine API functions

----------

## `user.h`

Defines the user data structure:

-   `username`
-   `highscore`
-   `current_score`
-   `current_hp`

----------

## `hud.h`

Defines the HUD data structure:

uint8_t  hp_x;  
uint8_t  hp_y;  
uint8_t  score_x;  
uint8_t  score_y;  
uint8_t  hud_h;  
uint8_t  hud_w;  
bool  display_hp;
