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

static void cursor_paint(actor_t* actor) {
    actor_cursor_simple_t* cursor = (actor_cursor_simple_t*)actor;
    if (cursor->cursor && cursor->mask)
        gfx_blit_draw(cursor->cursor->blocks, cursor->mask->blocks, actor_cursor_simple_corner(cursor),
                      cursor->cursor->width, cursor->cursor->height);
    actor_base_paint(actor);                // super: any children, over the cursor
}

static void cursor_deinit(actor_component_t* c) {
    actor_cursor_simple_deinit((actor_cursor_simple_t*)c);
}

static const actor_ftable_t ACTOR_CURSOR_SIMPLE_FTABLE = { { cursor_deinit }, cursor_paint, actor_base_update };

uint32_t actor_cursor_simple_corner(const actor_cursor_simple_t* cursor) {
    return GFX_POINT(cursor->base.pos.x - cursor->hotspot.x, cursor->base.pos.y - cursor->hotspot.y);
}

void actor_cursor_simple_init(actor_cursor_simple_t* cursor, gfx_strip_t* strip, uint16_t pair, gfx_point_t hotspot) {
    assert(cursor && strip);
    actor_init(&cursor->base, &ACTOR_CURSOR_SIMPLE_FTABLE);
    cursor->cursor = gfx_strip_slice(strip, 2 * pair);
    cursor->mask = gfx_strip_slice(strip, 2 * pair + 1);
    cursor->hotspot = hotspot;
}

void actor_cursor_simple_deinit(actor_cursor_simple_t* cursor) {
    assert(cursor);
    gfx_slice_free(cursor->cursor);
    gfx_slice_free(cursor->mask);
    cursor->cursor = cursor->mask = NULL;
    actor_deinit(&cursor->base);
}

actor_cursor_simple_t* actor_cursor_simple_new(actor_composite_t* parent, gfx_strip_t* strip, uint16_t pair,
                                               gfx_point_t hotspot) {
    actor_cursor_simple_t* cursor = malloc(sizeof(*cursor));
    if (!cursor) { errno = ENOMEM; goto error; }
    actor_cursor_simple_init(cursor, strip, pair, hotspot);
    if (!cursor->cursor || !cursor->mask) {
        actor_cursor_simple_deinit(cursor);
        free(cursor);
        errno = ENOMEM;
        goto error;
    }
    actor_component_set_parent((actor_component_t*)cursor, parent);
    return cursor;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_cursor_simple_free(actor_cursor_simple_t* cursor) {
    actor_free((actor_t*)cursor);
}

uint32_t actor_cursor_simple_load_pbm(const char* bitmap_path, const char* hotspot_path) {
return 0;
}
