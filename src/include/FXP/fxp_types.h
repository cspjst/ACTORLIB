/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       10:6 signed fixed point, one type for CGA, HGA and VGA
 *
 * fxp16_t is a 16-bit signed fixed-point value with a 10:6 split (10 integer bits, 6 fractional bits,
 * two's complement), stored as int16_t. Its range is -512.0 to +511.984375 in steps of 1/64 (0.015625),
 * chosen from the DOS display modes of the 8088 era (see README). pi is 201/64 = 3.140625, 0.031% off.
 */
#ifndef FXP_TYPES_H
#define FXP_TYPES_H

#include <stdint.h>

#define FXP_INTEGRAL_BITS    10
#define FXP_FRACTIONAL_BITS  6

#define FXP_PART_WHOLE_MASK  0xFFC0    // 1111111111.000000
#define FXP_PART_FRAC_MASK   0x003F    // 0000000000.111111

typedef int16_t fxp16_t;

/**
 * an angle in binary angular measurement, 8 bits: 256 steps a turn, 64 a right angle, 1.40625 degrees a step
 * wraps for free, as a byte does
 */
typedef uint8_t fxp_bam8_t;

#endif
