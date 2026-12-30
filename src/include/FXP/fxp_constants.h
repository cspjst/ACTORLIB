/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *  @brief       Constants
 */
#ifndef FXP_CONSTANTS_H
#define FXP_CONSTANTS_H

#define FXP_ONE     64      // 1.0
#define FXP_HALF    32      // 0.5
#define FXP_PI      201     // 3.140625, 0.031% under pi

// an integer constant as fxp16_t, at compile time: FXP_FIX_INT(3) is 3.0
#define FXP_FIX_INT(i)      ((fxp16_t)((i) * FXP_ONE))

#endif
