#ifndef FLAPPY_BIRD_CONFIG_H
#define FLAPPY_BIRD_CONFIG_H

#define TILE_PLAYER_ID 0
#define TILE_PIPE_ID 4

#define UNIT_SPRITE_SIZE 8     // in pixels

#define SUBPIXEL_SCALE 16       // number of subpixels per pixel for fixed-point calculations

#define GRAVITY 6               // in subpixels per frame
#define JUMP_VELOCITY -80       // in subpixels per frame
#define MAX_FALL_VELOCITY 40    // in subpixels per frame

#define STARTING_BIRD_X 40      // in pixels
#define STARTING_BIRD_Y 72      // in pixels
#define BIRD_WIDTH 16           // in pixels
#define BIRD_HEIGHT 15          // in pixels

#define SCREEN_TOP 14           // in pixels
#define SCREEN_BOTTOM 160       // in pixels

#define MAX_PIPE_NUMBER 2
#define PIPE_GAP_SIZE 64        // in pixels

#define MIN_GAP_Y (SCREEN_TOP + UNIT_SPRITE_SIZE + PIPE_GAP_SIZE)  // 86
#define MAX_GAP_Y (SCREEN_BOTTOM - UNIT_SPRITE_SIZE)               // 152

#endif // FLAPPY_BIRD_CONFIG_H