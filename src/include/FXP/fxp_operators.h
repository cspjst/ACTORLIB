/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       Saturating arithmetic on fxp16_t
 *
 * Every operation returns, and nothing traps: a result outside fxp16_t saturates to FXP_MAX or FXP_MIN.
 * There is no INT 0 handler: fxp_div and fxp_mod guard their own divides.
 *
 * The short ones are #pragma aux bodies, inlined at each call. Where one jumps, the instructions it jumps
 * over are written as bytes, so the jump's offset is fixed (the inline assembler has no labels).
 * fxp_div and fxp_sqrt's core are .asm files.
 */
#ifndef FXP_OPERATORS_H
#define FXP_OPERATORS_H

#include "fxp_types.h"

// lhs + rhs, saturated
fxp16_t fxp_add(fxp16_t lhs, fxp16_t rhs);
#pragma aux fxp_add =           \
    "add ax, dx"                \
    0x71 0x06                   /* jno  +6: in range, done */                       \
    0x99                        /* cwd: dx = FFFFh if the wrapped sum is negative */ \
    0x8B 0xC2                   /* mov  ax, dx */                                   \
    0x35 0x00 0x80              /* xor  ax, 8000h: 7FFFh for a positive overflow, 8000h for a negative */ \
    parm [ax] [dx]              \
    value [ax]                  \
    modify exact [ax dx];

// lhs - rhs, saturated
fxp16_t fxp_sub(fxp16_t lhs, fxp16_t rhs);
#pragma aux fxp_sub =           \
    "sub ax, dx"                \
    0x71 0x06                   /* jno  +6: in range, done */                       \
    0x99                        /* cwd: dx = FFFFh if the wrapped difference is negative */ \
    0x8B 0xC2                   /* mov  ax, dx */                                   \
    0x35 0x00 0x80              /* xor  ax, 8000h */                                \
    parm [ax] [dx]              \
    value [ax]                  \
    modify exact [ax dx];

// lhs * rhs, saturated: the 32-bit product fits fxp16_t after the shift only if its high word is -32..31
fxp16_t fxp_mul(fxp16_t lhs, fxp16_t rhs);
#pragma aux fxp_mul =           \
    "imul dx"                   /* dx:ax = lhs * rhs */                             \
    "add dx, 32"                /* high word -32..31 becomes 0..63 */               \
    "cmp dx, 63"                \
    0x77 0x1D                   /* ja   +29: out of range, saturate */              \
    0x83 0xEA 0x20              /* sub  dx, 32: the high word back */               \
    0xD1 0xFA 0xD1 0xD8         /* sar  dx, 1 ; rcr ax, 1: dx:ax >>= 1, six times */ \
    0xD1 0xFA 0xD1 0xD8         \
    0xD1 0xFA 0xD1 0xD8         \
    0xD1 0xFA 0xD1 0xD8         \
    0xD1 0xFA 0xD1 0xD8         \
    0xD1 0xFA 0xD1 0xD8         \
    0xEB 0x0B                   /* jmp  +11: done */                                \
    0x83 0xEA 0x20              /* sub  dx, 32: the high word, with the product's sign */ \
    0x8B 0xC2                   /* mov  ax, dx */                                   \
    0x99                        /* cwd: dx = FFFFh if the product is negative */    \
    0x8B 0xC2                   /* mov  ax, dx */                                   \
    0x35 0xFF 0x7F              /* xor  ax, 7FFFh: 7FFFh if positive, 8000h if negative */ \
    parm [ax] [dx]              \
    value [ax]                  \
    modify exact [ax dx];

// lhs / rhs, truncated toward zero, saturated: divide by zero gives FXP_MAX or FXP_MIN by lhs's sign
fxp16_t fxp_div(fxp16_t lhs, fxp16_t rhs);
// "*" undecorated name for .asm (fxp_div.asm); lhs in AX, rhs in DX
#pragma aux fxp_div "*" parm [ax] [dx] value [ax] modify exact [ax bx cx dx];

// the remainder of x / y, with x's sign (as C's %); y = 0 gives 0, and so does y = -1/64, so -512 mod -1/64 can't overflow
fxp16_t fxp_mod(fxp16_t x, fxp16_t y);
#pragma aux fxp_mod =           \
    "mov bx, dx"                \
    "inc bx"                    /* y = -1 becomes 0, y = 0 becomes 1 */             \
    "cmp bx, 1"                 \
    0x76 0x08                   /* jbe  +8: y was 0 or -1, the result is 0 */       \
    0x4B                        /* dec  bx: y */                                    \
    0x99                        /* cwd: dx:ax = x */                                \
    0xF7 0xFB                   /* idiv bx: dx = remainder */                       \
    0x8B 0xC2                   /* mov  ax, dx */                                   \
    0xEB 0x02                   /* jmp  +2: done */                                 \
    0x31 0xC0                   /* xor  ax, ax */                                   \
    parm [ax] [dx]              \
    value [ax]                  \
    modify exact [ax bx dx];

// x * x, saturated
static inline fxp16_t fxp_pow2(fxp16_t x) { return fxp_mul(x, x); }

// the square root, the exact floor at 10:6 resolution; a negative x sets errno to EDOM and returns 0
fxp16_t fxp_sqrt(fxp16_t x);

#endif
