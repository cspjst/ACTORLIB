/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef FXP_VERSION_H
#define FXP_VERSION_H

#define FXP_VERSION_MAJOR  0
#define FXP_VERSION_MINOR  1
#define FXP_VERSION_PATCH  0

/**
 * single comparable value: 0xMMmm (major high byte, minor low byte)
 * matches the way DOS reports its own version (major in AH, minor in AL)
 */
#define FXP_VERSION        ((FXP_VERSION_MAJOR << 8) | FXP_VERSION_MINOR)

/**
 * full comparable value: 0xMMmmpp (major, minor and patch a byte each), a long
 * for the minimum-version checks, which must be able to name a patch
 */
#define FXP_VERSION_FULL   ((FXP_VERSION_MAJOR * 65536L) | (FXP_VERSION_MINOR << 8) | FXP_VERSION_PATCH)

#define FXP_VERSION_STRING "0.1.0"

/**
* @brief   Version of FXP.LIB as built.
*
* Packed as 0xMMmm: major in the high byte, minor in the low byte.
* Compare with the FXP_VERSION macro to detect a header/library mismatch.
*/
unsigned int fxp_version();

/**
* @brief   Full version string of FXP.LIB as built, e.g. "1.2.3".
*
* Includes the patch number, which fxp_version() omits.
*/
const char* fxp_version_string();

#endif
