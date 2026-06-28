#ifndef BULLET_HELL_SYSTEM_WAIFU_H
#define BULLET_HELL_SYSTEM_WAIFU_H

#include <stdint.h>
#include <stdbool.h>

void init_waifu_intro(void);
void update_waifu_intro(void);
bool waifu_intro_finished(void);
void waifu_hide_intro(void);

// New reusable API
// lines: array of C strings in ROM to display as speech
// count: number of lines
// slide_from_right: if true, slide in from right to left; otherwise from left to right
void waifu_show(const char **lines, uint8_t count, uint8_t slide_from_right);
// Call every frame to update waifu state (slides, messages)
void waifu_update(void);
// Returns true if waifu is currently visible or animating
uint8_t waifu_is_active(void);

// Dialogue system using HUD
// Enable dialogue display for waifu (called internally by waifu_show)
void waifu_dialogue_enable(void);
// Disable dialogue display and clear HUD
void waifu_dialogue_disable(void);
// Returns 1 if all dialogue lines have been shown
uint8_t waifu_dialogue_finished(void);
// Update dialogue display (navigate with A/START button)
void waifu_dialogue_update(void);

#endif
