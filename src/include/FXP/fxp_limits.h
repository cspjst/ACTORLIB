/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       Numeric limits for fxp16_t
 *
 * Every operation saturates: a result too big or too small for fxp16_t becomes FXP_MAX or FXP_MIN.
 */
#ifndef FXP_LIMITS_H
#define FXP_LIMITS_H

#define FXP_MAX             32767       // 0111111111.111111 = +511.984375
#define FXP_MIN             (-32767 - 1) // 1000000000.000000 = -512.0, the two's complement minimum
#define FXP_MAXINT          511
#define FXP_MININT          (-512)
#define FXP_FRACTIONAL_MIN  0.015625    // 0000000000.000001 = 1/64

#endif
