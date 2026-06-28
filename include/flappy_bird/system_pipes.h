#ifndef FLAPPY_BIRD_SYSTEM_PIPES_H
#define FLAPPY_BIRD_SYSTEM_PIPES_H

#include <stdint.h>

/**
 * @brief Initializes the pipes' positions and sprite data.
 */
void init_pipes(void);

/**
 * @brief Updates the pipes' positions and handles pipe spawning and despawning.
 * @warning This should be called after init_pipes().
 */
void update_pipes(void);

/**
 * @brief Renders the pipes on the screen.
 * @note This should be called after update_pipes().
 * @warning This should be called after update_pipes().
 */
void render_pipes(void);

/**
 * @brief Returns the current score based on how many pipes have been passed.
 * @return Current score
 */
uint16_t get_score(void);

/**
 * @brief Returns the number of active pipes currently on the screen.
 * @return Number of active pipes
 */
uint8_t get_active_pipe_count(void);

/**
 * @brief Retrieves the position of a specific pipe for collision detection.
 * @param pipe_idx Index of the pipe (0-indexed)
 * @param x Pointer to store the pipe's X coordinate (in pixels)
 * @param gap_top Pointer to store the Y coordinate of the top of the gap (in pixels)
 * @param gap_bottom Pointer to store the Y coordinate of the bottom of the gap (in pixels)
 * @note If pipe_idx is out of range, the parameters will not be modified.
 * @warning This should be called after init_pipes().
 */
void get_pipe_info(uint8_t pipe_idx, uint8_t* x, uint8_t* gap_top, uint8_t* gap_bottom);

/**
 * @brief Enable or disable pipe updates (movement/spawning).
 * @param active 1 to enable updates, 0 to freeze pipes
 */
void set_pipes_active(uint8_t active);

#endif // FLAPPY_BIRD_SYSTEM_PIPES_H