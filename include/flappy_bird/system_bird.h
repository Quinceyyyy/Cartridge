#ifndef FLAPPY_BIRD_SYSTEM_BIRD_H
#define FLAPPY_BIRD_SYSTEM_BIRD_H

/**
 * @brief Initializes the bird's position, velocity, and sprite data.
 */
void init_bird(void);

/**
 * @brief Updates the bird's position based on gravity and player input.
 * @warning This should be called after init_bird().
 */
void update_bird(void);

/**
 * @brief Renders the flappy bird given its internal position.
 * @note This should be called after update_bird().
 * @warning This should be called after init_bird().
 */
void render_bird(void);

/**
 * @brief Retrieves the bird's current position and dimensions for collision detection.
 * @param x Pointer to store the bird's X coordinate (in pixels)
 * @param y Pointer to store the bird's Y coordinate (in pixels)
 * @param width Pointer to store the bird's width (in pixels)
 * @param height Pointer to store the bird's height (in pixels)
 * @warning This should be called after init_bird().
 */
void get_bird_info(uint8_t* x, uint8_t* y, uint8_t* width, uint8_t* height);

/**
 * @brief Enable or disable bird updates (movement/physics).
 * @param active 1 to enable updates, 0 to freeze bird
 */
void set_bird_active(uint8_t active);

#endif // FLAPPY_BIRD_SYSTEM_BIRD_H