/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef DSA_VERSION_H
#define DSA_VERSION_H

#define DSA_VERSION_MAJOR  0
#define DSA_VERSION_MINOR  2
#define DSA_VERSION_PATCH  0

/**
 * single comparable value: 0xMMmm (major high byte, minor low byte)
 * matches the way DOS reports its own version (major in AH, minor in AL)
 */
#define DSA_VERSION        ((DSA_VERSION_MAJOR << 8) | DSA_VERSION_MINOR)

/**
 * full comparable value: 0xMMmmpp (major, minor and patch a byte each), a long
 * for the minimum-version checks, which must be able to name a patch
 */
#define DSA_VERSION_FULL   ((DSA_VERSION_MAJOR * 65536L) | (DSA_VERSION_MINOR << 8) | DSA_VERSION_PATCH)

#define DSA_VERSION_STRING "0.2.0"

/**
* @brief   Version of DSA.LIB as built.
*
* Packed as 0xMMmm: major in the high byte, minor in the low byte.
* Compare with the DSA_VERSION macro to detect a header/library mismatch.
*/
unsigned int dsa_version();

/**
* @brief   Full version string of DSA.LIB as built, e.g. "1.2.3".
*
* Includes the patch number, which dsa_version() omits.
*/
const char* dsa_version_string();

#endif
