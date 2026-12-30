/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       Sine and cosine by binary angular measurement (BAM8) and one quarter table
 *  @url         https://en.wikipedia.org/wiki/Binary_angular_measurement
 *
 * An angle is a fxp_bam8_t: 256 steps a turn, 64 a right angle. It wraps for free, as a byte does, so turning
 * is a += step, and there is no division. One step is 1.40625 degrees, about as fine as a 6-bit fraction can
 * show: sin changes by under 1/64 between steps over most of the curve.
 * The table is 65 words (130 bytes), 0 to 90 degrees inclusive, in the code segment (fxp_trigonometry.asm).
 */
#ifndef FXP_TRIGONOMETRY_H
#define FXP_TRIGONOMETRY_H

#include "fxp_types.h"

#define FXP_BAM8_CIRCLE     256     // steps a turn
#define FXP_BAM8_QUADRANT   64      // steps a right angle

// degrees -> fxp_bam8_t, rounded to the nearest step, for constants: FXP_DEG(90) is 64, FXP_DEG(-90) is 192
#define FXP_DEG(d)  ((fxp_bam8_t)(((long)(d) * FXP_BAM8_CIRCLE + ((d) < 0 ? -180 : 180)) / 360))

// sin(a), -1.0..1.0 as -64..64
fxp16_t fxp_sin(fxp_bam8_t a);
// "*" undecorated name for .asm; a in AL (passed in AX: Watcom pushes a byte declared parm [al])
#pragma aux fxp_sin "*" parm [ax] value [ax] modify exact [ax bx cx];

// cos(a) = sin(a + 64), -1.0..1.0 as -64..64
fxp16_t fxp_cos(fxp_bam8_t a);
#pragma aux fxp_cos "*" parm [ax] value [ax] modify exact [ax bx cx];

#endif
