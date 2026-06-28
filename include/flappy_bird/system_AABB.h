#ifndef FLAPPY_BIRD_SYSTEM_AABB_H
#define FLAPPY_BIRD_SYSTEM_AABB_H

#include <stdint.h>

/**
 * @brief Checks for collision between two axis-aligned bounding boxes (AABBs).
 * @param x1 X coordinate of the top-left corner of the first box
 * @param y1 Y coordinate of the top-left corner of the first box
 * @param w1 Width of the first box
 * @param h1 Height of the first box
 * @param x2 X coordinate of the top-left corner of the second box
 * @param y2 Y coordinate of the top-left corner of the second box
 * @param w2 Width of the second box
 * @param h2 Height of the second box
 * @return 1 if the boxes collide, 0 otherwise
 */
int8_t check_AABB_collision(int16_t x1, int16_t y1, int16_t w1, int16_t h1,
                            int16_t x2, int16_t y2, int16_t w2, int16_t h2);

#endif // FLAPPY_BIRD_SYSTEM_AABB_H