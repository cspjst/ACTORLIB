# Copyright (c) 2026 Jeremy Simon Thornton, License: MIT
cmake_minimum_required(VERSION 3.10)

# Toolchain (DOS / I86 / wcl) comes from cmk.sh -D flags.
project(ACTORLIB VERSION 0.0.1 LANGUAGES C)

# Compiler options
# Reference: https://users.pja.edu.pl/~jms/qnx/help/watcom/compiler-tools/cpopts.html
add_compile_options(
    -0          # 8086/8088 instructions only
    -bt=dos     # Target DOS
    -ml         # Large memory model: MUST match every program linking this lib
    -za99       # C99 (partial in OW2)
    -zp1        # 1-byte struct packing (structs are filled from asm)
    -ox         # Full optimisation (note: implies -s, no stack checks)
    -os         # Favour size
    -d1         # Line numbers for the debugger; -d2, full debug info, turns the optimiser off
    -w2         # Warning level 2
    -zq         # Quiet
)

# Graphics adapter for GFX/gfx.h: GFX_CGA
add_compile_definitions(GFX_CGA)

# Dependencies
# Vendored copies: include/{CGA,MOUSE,ENV,BIOS}/*.h, lib/{CGA,MOUSE,ENV,BIOS}.lib
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
set(CGA_LIB   ${CMAKE_CURRENT_SOURCE_DIR}/lib/CGA.lib)
set(MOUSE_LIB ${CMAKE_CURRENT_SOURCE_DIR}/lib/MOUSE.lib)
set(ENV_LIB   ${CMAKE_CURRENT_SOURCE_DIR}/lib/ENV.lib)
set(BIOS_LIB  ${CMAKE_CURRENT_SOURCE_DIR}/lib/BIOS.lib)   # ENV.lib calls into BIOS.lib
set(FXP_LIB   ${CMAKE_CURRENT_SOURCE_DIR}/lib/FXP.lib)
set(DSA_LIB   ${CMAKE_CURRENT_SOURCE_DIR}/lib/DSA.lib)

# Sources
# Library code: ACTOR/*.c; GFX/ is headers only
file(GLOB ACTOR_SOURCES
    CONFIGURE_DEPENDS
    ACTOR/*.c
)
# Test harness and demos
file(GLOB TEST_SOURCES
    CONFIGURE_DEPENDS
    *.c
    ACTOR/*.c
    GFX/*.c
    TEST/*.c
    DEMO/*.c
)

# Versioning
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/README.md.in
    ${CMAKE_CURRENT_SOURCE_DIR}/../README.md
    @ONLY
)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/ACTOR/actor_version.h.in
    ${CMAKE_CURRENT_SOURCE_DIR}/ACTOR/actor_version.h
    @ONLY
)

# Build mode options
option(MAKE_LIB "Build ACTOR.lib, and link TEST.exe against it" OFF)  # or cmake -D MAKE_LIB=ON/OFF

if(MAKE_LIB)
    # ACTOR.lib from the library code; TEST.exe gets it only through the lib
    add_library(ACTORLIB STATIC ${ACTOR_SOURCES})
    set_target_properties(ACTORLIB PROPERTIES OUTPUT_NAME ACTOR)
    add_executable(TEST ${TEST_SOURCES})
    target_link_libraries(TEST PRIVATE ACTORLIB ${CGA_LIB} ${MOUSE_LIB} ${ENV_LIB} ${BIOS_LIB} ${FXP_LIB} ${DSA_LIB})
else()
    # Everything compiled straight into TEST.exe
    add_executable(TEST ${TEST_SOURCES} ${ACTOR_SOURCES})
    target_link_libraries(TEST PRIVATE ${CGA_LIB} ${MOUSE_LIB} ${ENV_LIB} ${BIOS_LIB} ${FXP_LIB} ${DSA_LIB})
endif()
