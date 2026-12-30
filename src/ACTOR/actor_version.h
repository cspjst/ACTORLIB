/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef ACTOR_VERSION_H
#define ACTOR_VERSION_H

#define ACTOR_VERSION_MAJOR  0
#define ACTOR_VERSION_MINOR  0
#define ACTOR_VERSION_PATCH  1

/**
 * single comparable value: 0xMMmm (major high byte, minor low byte)
 * matches the way DOS reports its own version (major in AH, minor in AL)
 */
#define ACTOR_VERSION        ((ACTOR_VERSION_MAJOR << 8) | ACTOR_VERSION_MINOR)

/**
 * full comparable value: 0xMMmmpp (major, minor and patch a byte each), a long
 * for the minimum-version checks, which must be able to name a patch
 */
#define ACTOR_VERSION_FULL   ((ACTOR_VERSION_MAJOR * 65536L) | (ACTOR_VERSION_MINOR << 8) | ACTOR_VERSION_PATCH)

#define ACTOR_VERSION_STRING "0.0.1"

#define ACTOR_MIN_CGA_VERSION   0x000206
#define ACTOR_MIN_MOUSE_VERSION 0x000200
#define ACTOR_MIN_ENV_VERSION   0x000000
#define ACTOR_MIN_BIOS_VERSION  0x000900
#define ACTOR_MIN_FXP_VERSION   0x000100
#define ACTOR_MIN_DSA_VERSION   0x000100

/**
* @brief   Version of ACTOR.LIB as built.
*
* Packed as 0xMMmm: major in the high byte, minor in the low byte.
* Compare with the ACTOR_VERSION macro to detect a header/library mismatch.
*/
unsigned int actor_version();

/**
* @brief   Full version string of ACTOR.LIB as built, e.g. "1.2.3".
*
* Includes the patch number, which actor_version() omits.
*/
const char* actor_version_string();

#endif
