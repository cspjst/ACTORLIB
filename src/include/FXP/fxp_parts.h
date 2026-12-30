/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       The whole and fractional parts of a 10:6 fixed point value
 */
#ifndef FXP_PARTS_H
#define FXP_PARTS_H

#include "fxp_types.h"

// the whole part, rounded toward -infinity (an arithmetic shift): -1.5 gives -2
#define fxp_part_whole(v)   ((fxp16_t)((fxp16_t)(v) >> FXP_FRACTIONAL_BITS))

// the fractional part, 0..63 sixty-fourths, always positive: -1.5 gives 32 (-2 + 32/64)
#define fxp_part_frac(v)    ((fxp16_t)((v) & FXP_PART_FRAC_MASK))

#endif
