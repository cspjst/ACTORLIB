/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * the mouse mover, a move handler (actor_mover_t) that keeps an actor where the mouse is, usually the cursor
 * + asks the mouse driver once a frame, in actor_update: there are no mouse move events
 * + the actor's children go with it, keeping their distance: to carry something, make it the cursor's child
 * + an optional constrainer says where the actor may go
 * @note set it on one actor only, the cursor: others should be carried by it, so that one reading moves them all
 * @warn the mouse driver must be there and reset first, after the graphics mode is set: see
 *  mouse_reset_get_installed_flag in MOUSELIB
 */
#ifndef ACTOR_MOVER_MOUSE_H
#define ACTOR_MOVER_MOUSE_H

#include "actor.h"
#include "actor_constrainer.h"

typedef struct {
    actor_mover_t base;
    const actor_constrainer_t* constrainer;     // borrowed; NULL for none: the driver keeps to the screen itself
} actor_mover_mouse_t;

/**
 * a mover that follows the mouse, as far as constrainer allows; NULL for no constrainer
 * @note the constrainer is borrowed: keep it while the mover is used
 */
void actor_mover_mouse_init(actor_mover_mouse_t* mouse, const actor_constrainer_t* constrainer);

#endif
