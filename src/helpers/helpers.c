
#include "helpers.h"
#include <stdint.h>






uint8_t str_len(const char *str)
{
    uint8_t i = 0;
    for(;str[i] != '\0';) { i++; }

    return i;
}

uint8_t uint_to_str(uint16_t val, unsigned char *buffer)
{
    if (val == 0) {
        buffer[0] = '0';
        return 1;
    }
    
    uint8_t len = 0;
    uint16_t temp = val;
    while (temp > 0) {
        len++;
        temp /= 10;
    }
    
    for (uint8_t i = len; i > 0; i--) {
        buffer[i - 1] = (val % 10) + '0';
        val /= 10;
    }
    return len;

}
