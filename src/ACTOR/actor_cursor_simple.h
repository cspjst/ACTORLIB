/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef ACTOR_CURSOR_SIMPLE_H
#define ACTOR_CURSOR_SIMPLE_H

#include "../GFX/gfx.h"

#include "actor.h"
#include "actor_cursor_set.h"

/**
 * a simple cursor as an actor: one image that never changes
 * + its bounds.point, the actor's, is the hotspot: the point that selects
 * + paints its image through its mask, placed so the hotspot lands on bounds.point; it may hang off the screen's edges
 * + its z is ACTOR_Z_TOP, so it is over everything else its parent has
 * + carries its children: they move with it, and go under it unless their z is ACTOR_Z_TOP too
 * + its image, mask and hotspot are cursor n of a borrowed set: see actor_cursor_set.h. It owns only its two slices
 * + the hotspot is the select point's offset in the cell: the centre of a cross, the tip of a finger
 */
typedef struct {
    actor_t         base;
    gfx_slice_t*    cursor;         // cursor bitmap
    gfx_slice_t*    mask;           // mask bitmap
    gfx_point_t     hotspot;        // the select point, in the cell
} actor_cursor_simple_t;

/**
 * a cursor showing cursor n of set, at 0, 0, unregistered
 * the set is borrowed: keep it until the cursor is freed
 * @warn n must be less than set->count (asserted)
 * @warn leaves cursor->cursor or ->mask NULL if a slice can't be made: check both, as actor_cursor_simple_new does,
 *  because painting doesn't
 * @param ftable the type's function table, or NULL for a simple cursor
 */
void actor_cursor_simple_init(
    actor_cursor_simple_t* cursor,
    const actor_cursor_set_t* set,
    uint16_t n,
    const actor_ftable_t* ftable
);

/**
 * frees the cursor's two slices, then the actor's children, as actor_deinit
 * @warn cursor must have no parent: free it instead, or set its parent to NULL first
 */
void actor_cursor_simple_deinit(actor_cursor_simple_t* cursor);

/**
 * a cursor from the heap, given to parent unless parent is NULL: as actor_cursor_simple_init
 * @return the cursor, or NULL and errno set
 */
actor_cursor_simple_t* actor_cursor_simple_new(actor_composite_t* parent, const actor_cursor_set_t* set, uint16_t n);

/**
 * free cursor and anything below it
 * @note accepts NULL
 */
void actor_cursor_simple_free(actor_cursor_simple_t* cursor);

/**
 * the simple cursor's paint: draws its image through its mask
 * @note for the ftable of a type that extends it, e.g. actor_cursor_stateful_t
 */
void actor_cursor_simple_paint(actor_t* actor);

/**
 * where the cursor paints: the top left of its cell, bounds.point less the hotspot
 * @note a save-under of the cell's width and height at this point covers all its paint touches, but not its children's
 * @note near the edges x or y may be negative: save with gfx_block_copy_bound and gfx_bound_hang, as the paint does
 */
gfx_point_t actor_cursor_simple_corner(const actor_cursor_simple_t* cursor);

#endif
