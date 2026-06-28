#pragma bank 255

#include "engine/fixed_math.h"

int16_t fx_mul(int16_t a, int16_t b)
{
    return (int16_t)(((int32_t)a * (int32_t)b) >> FX_FRAC_BITS);
}

int16_t fx_from_sin(uint16_t degrees)
{
    switch ((degrees % 360u) / 30u) {
        case 0:  return 0;
        case 1:  return 128;
        case 2:  return 222;
        case 3:  return 256;
        case 4:  return 222;
        case 5:  return 128;
        case 6:  return 0;
        case 7:  return -128;
        case 8:  return -222;
        case 9:  return -256;
        case 10: return -222;
        default: return -128;
    }
}

int16_t fx_from_cos(uint16_t degrees)
{
    switch ((degrees % 360u) / 30u) {
        case 0:  return 256;
        case 1:  return 222;
        case 2:  return 128;
        case 3:  return 0;
        case 4:  return -128;
        case 5:  return -222;
        case 6:  return -256;
        case 7:  return -222;
        case 8:  return -128;
        case 9:  return 0;
        case 10: return 128;
        default: return 222;
    }
}
