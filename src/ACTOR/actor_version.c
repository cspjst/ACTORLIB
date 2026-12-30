/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "actor_version.h"
#include "../include/CGA/cga_version.h"
#include "../include/MOUSE/mouse_version.h"
#include "../include/ENV/env_version.h"
#include "../include/BIOS/bios_version.h"
#include "../include/FXP/fxp_version.h"
#include "../include/DSA/dsa_version.h"

#if CGA_VERSION_FULL < ACTOR_MIN_CGA_VERSION
#pragma message("found CGALIB " CGA_VERSION_STRING)
#error vendored CGALIB headers incorrect version
#endif

#if MOUSE_VERSION_FULL < ACTOR_MIN_MOUSE_VERSION
#pragma message("found MOUSELIB " MOUSE_VERSION_STRING)
#error vendored MOUSELIB headers incorrect version
#endif

#if ENV_VERSION_FULL < ACTOR_MIN_ENV_VERSION
#pragma message("found ENVLIB " ENV_VERSION_STRING)
#error vendored ENVLIB headers incorrect version
#endif

#if BIOS_VERSION_FULL < ACTOR_MIN_BIOS_VERSION
#pragma message("found BIOSLIB " BIOS_VERSION_STRING)
#error vendored BIOSLIB headers incorrect version
#endif

#if FXP_VERSION_FULL < ACTOR_MIN_FXP_VERSION
#pragma message("found FXPLIB " FXP_VERSION_STRING)
#error vendored FXPLIB headers incorrect version
#endif

#if DSA_VERSION_FULL < ACTOR_MIN_DSA_VERSION
#pragma message("found DSALIB " DSA_VERSION_STRING)
#error vendored DSALIB headers incorrect version
#endif

unsigned int actor_version() {
    return ACTOR_VERSION;
}

const char* actor_version_string() {
    return ACTOR_VERSION_STRING;
}
