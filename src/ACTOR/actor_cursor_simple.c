/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "actor_cursor_simple.h"

#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void actor_cursor_simple_paint(actor_t* actor) {
    actor_cursor_simple_t* cursor = (actor_cursor_simple_t*)actor;
    gfx_blit_draw_bound(
        cursor->cursor->blocks,
        cursor->mask->blocks,
        actor_cursor_simple_corner(cursor).u,       // the hotspot lands on bounds.point
        cursor->cursor->width,
        cursor->cursor->height,
        gfx_bound_hang                              // near an edge, draw only what shows
    );
}

static void cursor_deinit(actor_component_t* c) {
    actor_cursor_simple_deinit((actor_cursor_simple_t*)c);
}

static const actor_ftable_t ACTOR_CURSOR_SIMPLE_FTABLE = {
    { cursor_deinit },
    actor_cursor_simple_paint,
    actor_base_update
};

gfx_point_t actor_cursor_simple_corner(const actor_cursor_simple_t* cursor) {
    gfx_point_t corner;
    corner.x = cursor->base.bounds.point.x - cursor->hotspot.x;
    corner.y = cursor->base.bounds.point.y - cursor->hotspot.y;
    return corner;
}

void actor_cursor_simple_init(
    actor_cursor_simple_t* cursor,
    const actor_cursor_set_t* set,
    uint16_t n,
    const actor_ftable_t* ftable
) {
    assert(cursor && set && n < set->count);
    if (!ftable) ftable = &ACTOR_CURSOR_SIMPLE_FTABLE;
    actor_init(&cursor->base, ftable);
    cursor->base.z = ACTOR_Z_TOP;           // no parent yet, so nothing to put in order
    cursor->cursor = gfx_strip_slice(set->strip, 2 * n);
    cursor->mask = gfx_strip_slice(set->strip, 2 * n + 1);
    cursor->hotspot = set->hotspots[n];
}

void actor_cursor_simple_deinit(actor_cursor_simple_t* cursor) {
    assert(cursor);
    gfx_slice_free(cursor->cursor);
    gfx_slice_free(cursor->mask);
    cursor->cursor = cursor->mask = NULL;
    actor_deinit(&cursor->base);
}

actor_cursor_simple_t* actor_cursor_simple_new(actor_composite_t* parent, const actor_cursor_set_t* set, uint16_t n) {
    actor_cursor_simple_t* cursor = malloc(sizeof(*cursor));
    if (!cursor) { errno = ENOMEM; goto error; }
    actor_cursor_simple_init(cursor, set, n, NULL);
    if (!cursor->cursor || !cursor->mask) {
        actor_cursor_simple_deinit(cursor);
        free(cursor);
        errno = ENOMEM;
        goto error;
    }
    actor_set_parent(&cursor->base, parent);
    return cursor;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_cursor_simple_free(actor_cursor_simple_t* cursor) {
    actor_free((actor_t*)cursor);
}
