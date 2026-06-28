
#ifndef USER_H
    #define USER_H

#include <stdint.h>


typedef struct {
    uint16_t hs;
    uint8_t current_hp;
    uint16_t current_score;
    uint8_t saved_flag;
} UserData;

extern UserData user_data;

#endif
