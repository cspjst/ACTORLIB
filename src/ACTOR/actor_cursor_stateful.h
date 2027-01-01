/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#ifndef ACTOR_CURSOR_STATEFUL_H
#define ACTOR_CURSOR_STATEFUL_H

#include <stdbool.h>
#include <stdint.h>

#include "../GFX/gfx.h"

#include "actor_cursor_set.h"
#include "actor_cursor_simple.h"

// state: which look the cursor has
#define ACTOR_CURSOR_RELEASED   0       // no button is down, e.g. a pointing hand
#define ACTOR_CURSOR_CLICKED    1       // one or more are, e.g. a fist
#define ACTOR_CURSOR_BUSY       2       // the program has something to finish first, e.g. an hourglass
#define ACTOR_CURSOR_STATES     3

// what the cursor looks like in one state
typedef struct {
    gfx_slice_t*    cursor;         // owned
    gfx_slice_t*    mask;           // owned
    gfx_point_t     hotspot;
} actor_cursor_look_t;

/**
 * a cursor that shows what the mouse is doing: released, clicked or busy
 * + it is a simple cursor whose look is swapped when its state changes, so it costs no more to paint, and
 *   actor_cursor_simple_corner works for it too: pass &cursor->base
 * + it has an event handler of its own, which hears the presses and releases sent to the root, from the mouse or a key.
 *   It never takes one: whatever is under the cursor is offered it next
 * + only the program knows when it is busy: tell it with actor_cursor_stateful_set_busy
 * + bounds.point is the hotspot whatever the look, so changing it doesn't move where the cursor points
 * @warn it is not offered what an actor before it takes, e.g. the root: a root handler should return false for presses
 *  and releases. Nor is it offered any while it isn't visible
 */
typedef struct {
    actor_cursor_simple_t base;     // its cursor, mask and hotspot are those of the look showing now
    actor_cursor_look_t looks[ACTOR_CURSOR_STATES];
    uint16_t        state;          // ACTOR_CURSOR_*: read it, but don't write it
    uint16_t        down;           // a bit for each button that is down: 1 << ACTOR_BUTTON_*
    bool            busy;
} actor_cursor_stateful_t;

/**
 * a cursor showing cursor released, clicked or busy of set, at 0, 0, unregistered, and released
 * the set is borrowed: keep it until the cursor is freed
 * @return false if a look can't be made: then deinit it, as it can't be painted
 * @warn each number must be less than set->count (asserted)
 */
bool actor_cursor_stateful_init(
    actor_cursor_stateful_t* cursor,
    const actor_cursor_set_t* set,
    uint16_t released,
    uint16_t clicked,
    uint16_t busy
);

/**
 * frees the cursor's looks, then the actor's children, as actor_deinit
 * @warn cursor must have no parent: free it instead, or set its parent to NULL first
 */
void actor_cursor_stateful_deinit(actor_cursor_stateful_t* cursor);

/**
 * a cursor from the heap, given to parent unless parent is NULL: as actor_cursor_stateful_init
 * @return the cursor, or NULL and errno set
 */
actor_cursor_stateful_t* actor_cursor_stateful_new(
    actor_composite_t* parent,
    const actor_cursor_set_t* set,
    uint16_t released,
    uint16_t clicked,
    uint16_t busy
);

/**
 * free cursor and anything below it
 * @note accepts NULL
 */
void actor_cursor_stateful_free(actor_cursor_stateful_t* cursor);

/**
 * show that the program is busy, or that it no longer is: then the cursor is clicked or released, as the buttons are
 * @note the screen changes at the next paint, so paint a frame before starting the long job
 * @warn not between saving what is under the cursor and painting it: the looks may have different corners
 */
void actor_cursor_stateful_set_busy(actor_cursor_stateful_t* cursor, bool busy);

#endif
