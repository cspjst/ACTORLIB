/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       Conversions to and from fxp16_t
 *
 * fix: onto the 10:6 number line; unfix: off it
 * The unfix calls are #pragma aux bodies: inlined at each call, no call or return
 */
#ifndef FXP_CONVERSIONS_H
#define FXP_CONVERSIONS_H

#include "fxp_types.h"
#include "fxp_constants.h"

// int -> fxp16_t; i must be -512..511
static inline fxp16_t fxp_fix_int(int i) { return (fxp16_t)(i << FXP_FRACTIONAL_BITS); }

// float -> fxp16_t, rounded to nearest, ties away from zero, saturated to FXP_MIN..FXP_MAX
// @note links the float emulator on a PC without an 8087, as does anything else in fxp_conversions.c
fxp16_t fxp_fix_float(float f);

// a 32-bit value already in 10:6 scale (e.g. a wide intermediate) -> fxp16_t, saturated to FXP_MIN..FXP_MAX
fxp16_t fxp_saturate(int32_t n);

// fxp16_t -> float
static inline float fxp_unfix_float(fxp16_t x) { return (float)x / (float)FXP_ONE; }

// fxp16_t -> int16_t, toward -infinity: six arithmetic shifts (the 8086 has no immediate shift count)
int16_t fxp_unfix_floor(fxp16_t x);
#pragma aux fxp_unfix_floor =   \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    parm [ax]                   \
    value [ax]                  \
    modify exact [ax];

// fxp16_t -> int16_t, toward zero: a negative x is biased by 63 before the floor (no branch)
int16_t fxp_unfix_truncate(fxp16_t x);
#pragma aux fxp_unfix_truncate = \
    "cwd"                       /* dx = 0, or FFFFh if x is negative */ \
    "and dx, 63"                /* the bias, for a negative x only */   \
    "add ax, dx"                \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    parm [ax]                   \
    value [ax]                  \
    modify exact [ax dx];

// fxp16_t -> int16_t, toward +infinity: the floor, plus 1 if any fractional bit is set (no branch, no overflow)
int16_t fxp_unfix_ceiling(fxp16_t x);
#pragma aux fxp_unfix_ceiling = \
    "mov dx, ax"                \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "and dx, 63"                /* the fraction */                      \
    "neg dx"                    /* CF = 1 if it isn't 0 */              \
    "adc ax, 0"                 \
    parm [ax]                   \
    value [ax]                  \
    modify exact [ax dx];

// fxp16_t -> int16_t, to nearest, ties toward +infinity: the floor, plus fraction bit 5 (the half; no overflow)
int16_t fxp_unfix_round(fxp16_t x);
#pragma aux fxp_unfix_round =   \
    "mov dx, ax"                \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "sar ax, 1"                 \
    "shl dl, 1"                 /* fraction bit 5 ... */                \
    "shl dl, 1"                 \
    "shl dl, 1"                 /* ... into CF */                       \
    "adc ax, 0"                 \
    parm [ax]                   \
    value [ax]                  \
    modify exact [ax dx];

#endif
