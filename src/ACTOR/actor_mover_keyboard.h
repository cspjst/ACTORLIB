/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * the keyboard mover, a move handler (actor_mover_t) that moves an actor while keys are held, the arrows to begin with
 * + put it on the cursor and a program can be used without a mouse: see actor_mover_mouse.h
 * + two keys held together move it diagonally, and opposite keys cancel out
 * + the actor's children go with it, so a cursor carries things just as it does with the mouse
 * @warn BIOSLIB's keyboard handler must be installed: see bios_keyboard_handler.h. Read what is typed or call
 *  bios_keyboard_flush once a frame, or the BIOS beeps
 */
#ifndef ACTOR_MOVER_KEYBOARD_H
#define ACTOR_MOVER_KEYBOARD_H

#include <stdint.h>

#include "actor.h"
#include "actor_constrainer.h"
#include "../include/BIOS/bios_keyboard_scan_codes.h"

typedef struct {
    actor_mover_t base;
    const actor_constrainer_t* constrainer;
    int16_t dx;                                 // pixels a frame, left and right
    int16_t dy;                                 // and up and down
    bios_keyboard_scan_code_t left;             // the keys: changeable after init
    bios_keyboard_scan_code_t right;
    bios_keyboard_scan_code_t up;
    bios_keyboard_scan_code_t down;
} actor_mover_keyboard_t;

/**
 * a mover that goes dx or dy pixels a frame while an arrow key is held, as far as constrainer allows
 * @note for other keys write left, right, up and down afterwards, e.g. so two players can share a keyboard
 * @note the constrainer is borrowed: keep it while the mover is used
 * @warn the constrainer can't be NULL: unlike the mouse, there is no driver to keep the actor on the screen. It is
 *  checked here, once, and not each frame
 */
void actor_mover_keyboard_init(
    actor_mover_keyboard_t* keyboard,
    const actor_constrainer_t* constrainer,
    int16_t dx,
    int16_t dy
);

#endif
