#ifndef FIXED_MATH_H
#define FIXED_MATH_H

#include <stdint.h>

#define FX_FRAC_BITS 8
#define FX_SCALE     (1 << FX_FRAC_BITS)

/* Use only for compile-time constants like FX_CONST(1.25). */
#define FX_CONST(value) ((int16_t)((value) * FX_SCALE))

#define fx_from_int(value) ((int16_t)((value) << FX_FRAC_BITS))
#define fx_from_pixel(pixel) ((uint16_t)(pixel) << FX_FRAC_BITS)
#define fx_to_pixel(value) ((uint8_t)((value) >> FX_FRAC_BITS))
#define fx_pos_add_vel(pos, vel) ((uint16_t)((pos) + (vel)))

int16_t fx_mul(int16_t a, int16_t b);
int16_t fx_from_sin(uint16_t degrees);
int16_t fx_from_cos(uint16_t degrees);

#endif
