/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * the mouse's events: turns its buttons going down and coming up into events for the actors
 * + each button sends ACTOR_EVENT_PRESS and ACTOR_EVENT_RELEASE
 * + the mouse driver's interrupt puts them in a ring buffer as they happen, and once a frame the program takes them out
 *   and sends them on. So none is missed, they come in order, and no actor's code runs inside the interrupt
 * + there is no event for moving: see actor_mover_mouse.h
 */
#ifndef ACTOR_EVENT_MOUSE_H
#define ACTOR_EVENT_MOUSE_H

#include "actor.h"

/**
 * start listening to the buttons
 * @note reset the driver and set the graphics mode first. A reset stops the events: install again after one
 * @note it stops by itself when the program ends, however it ends: see MOUSELIB's mouse_handler.h
 * @warn there must be a mouse driver: calling one that isn't there can crash an XT. See mouse_reset_get_installed_flag
 */
void actor_event_mouse_install();

/**
 * stop listening; events not yet sent are lost
 * @note does nothing if nothing is installed
 */
void actor_event_mouse_remove();

/**
 * send root an event for each time a button has gone down or come up since the last call, in order
 * + they happen where cursor is, its bounds.point: where the player sees it pointing
 * @note call it once a frame, before actor_update; with no mouse it does nothing
 * @note there is room for 16 between calls, and any more are lost
 * @warn a handler must not free cursor
 */
void actor_event_mouse_send(actor_t* root, const actor_t* cursor);

#endif
