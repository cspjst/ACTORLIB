/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef ACTOR_CURSOR_SIMPLE_H
#define ACTOR_CURSOR_SIMPLE_H

#include "../GFX/gfx.h"

#include "actor.h"

/**
 * a simple cursor as an actor: one image that never changes
 * + its pos, the actor's, is the hotspot: the point that selects
 * + paints its image through its mask, placed so the hotspot lands on pos; it may hang off the edges of the screen
 * + its z is ACTOR_Z_TOP, so it is over everything else its parent has
 * + carries its children: they move with it, and go under it unless their z is ACTOR_Z_TOP too
 * + owns its two slices, made from a borrowed strip of image and mask pairs (img\CURSORS.PBM: pair n is cells 2n, 2n + 1)
 * + the hotspot is the select point's offset in the cell: the centre of a cross, the tip of a finger (img\CURSORS.POS)
 */
typedef struct {
    actor_t         base;
    gfx_slice_t*    cursor;         // cursor bitmap
    gfx_slice_t*    mask;           // mask bitmap
    gfx_point_t     hotspot;        // the select point, in the cell
} actor_cursor_simple_t;

/**
 * a cursor showing pair n of strip, with its hotspot, at 0, 0, unregistered
 * the strip is borrowed: keep it until the cursor is freed
 * @warn leaves cursor->cursor or ->mask NULL if a slice can't be made: actor_cursor_simple_new checks
 */
void actor_cursor_simple_init(actor_cursor_simple_t* cursor, gfx_strip_t* strip, uint16_t pair, gfx_point_t hotspot);

/**
 * frees the cursor's two slices, then the actor's children, as actor_deinit
 * @warn cursor must have no parent: free it instead, or set its parent to NULL first
 */
void actor_cursor_simple_deinit(actor_cursor_simple_t* cursor);

/**
 * a cursor from the heap, given to parent unless parent is NULL
 * @return the cursor, or NULL and errno set
 */
actor_cursor_simple_t* actor_cursor_simple_new(actor_composite_t* parent, gfx_strip_t* strip, uint16_t pair,
                                               gfx_point_t hotspot);

/**
 * free cursor and anything below it
 * @note accepts NULL
 */
void actor_cursor_simple_free(actor_cursor_simple_t* cursor);

/**
 * where the cursor paints: the top left of its cell, pos less the hotspot
 * @note a save-under of the cell's width and height at this point covers all its paint touches, but not its children's
 * @note near the edges x or y may be negative: save with gfx_block_copy_bound and gfx_bound_hang, as the paint does
 */
gfx_point_t actor_cursor_simple_corner(const actor_cursor_simple_t* cursor);

uint32_t actor_cursor_simple_load_pbm(const char* bitmap_path, const char* hotspot_path);

#endif
