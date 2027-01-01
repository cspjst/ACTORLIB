/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_cursor_stateful.h"

#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

// cursor n of set; its cursor or mask is NULL if it can't be made
static void make_look(actor_cursor_look_t* look, const actor_cursor_set_t* set, uint16_t n) {
    look->cursor = gfx_strip_slice(set->strip, 2 * n);
    look->mask = gfx_strip_slice(set->strip, 2 * n + 1);
    look->hotspot = set->hotspots[n];
}

// wear the look of state
static void show(actor_cursor_stateful_t* cursor, uint16_t state) {
    const actor_cursor_look_t* look = &cursor->looks[state];
    cursor->base.cursor = look->cursor;
    cursor->base.mask = look->mask;
    cursor->base.hotspot = look->hotspot;
    cursor->state = state;
}

// work out the state from what is known
static void refresh(actor_cursor_stateful_t* cursor) {
    show(cursor, cursor->busy ? ACTOR_CURSOR_BUSY : cursor->down ? ACTOR_CURSOR_CLICKED : ACTOR_CURSOR_RELEASED);
}

// hear each press and release, and let it go on to the others
static bool cursor_handle(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    actor_cursor_stateful_t* cursor = (actor_cursor_stateful_t*)actor;
    (void)handler;
    if (event->type == ACTOR_EVENT_PRESS) cursor->down |= 1 << event->button;
    else if (event->type == ACTOR_EVENT_RELEASE) cursor->down &= ~(1 << event->button);
    else return false;
    refresh(cursor);
    return false;
}

static void cursor_deinit(actor_component_t* c) {
    actor_cursor_stateful_deinit((actor_cursor_stateful_t*)c);
}

static const actor_event_handler_t CURSOR_HANDLER = { cursor_handle };

static const actor_ftable_t ACTOR_CURSOR_STATEFUL_FTABLE = {
    { cursor_deinit },
    actor_cursor_simple_paint,
    actor_base_update
};

bool actor_cursor_stateful_init(
    actor_cursor_stateful_t* cursor,
    const actor_cursor_set_t* set,
    uint16_t released,
    uint16_t clicked,
    uint16_t busy
) {
    bool made = true;
    assert(cursor && set && released < set->count && clicked < set->count && busy < set->count);
    actor_cursor_simple_init(&cursor->base, set, released, &ACTOR_CURSOR_STATEFUL_FTABLE);
    // 1. the simple cursor has made the first look
    cursor->looks[ACTOR_CURSOR_RELEASED].cursor = cursor->base.cursor;
    cursor->looks[ACTOR_CURSOR_RELEASED].mask = cursor->base.mask;
    cursor->looks[ACTOR_CURSOR_RELEASED].hotspot = cursor->base.hotspot;
    // 2. and these are the others
    make_look(&cursor->looks[ACTOR_CURSOR_CLICKED], set, clicked);
    make_look(&cursor->looks[ACTOR_CURSOR_BUSY], set, busy);
    for (uint16_t i = 0; i < ACTOR_CURSOR_STATES; ++i)
        if (!cursor->looks[i].cursor || !cursor->looks[i].mask) made = false;
    cursor->down = 0;
    cursor->busy = false;
    refresh(cursor);
    actor_set_event_handler(&cursor->base.base, &CURSOR_HANDLER);
    return made;
}

void actor_cursor_stateful_deinit(actor_cursor_stateful_t* cursor) {
    assert(cursor);
    for (uint16_t i = 0; i < ACTOR_CURSOR_STATES; ++i) {
        gfx_slice_free(cursor->looks[i].cursor);
        gfx_slice_free(cursor->looks[i].mask);
        cursor->looks[i].cursor = cursor->looks[i].mask = NULL;
    }
    cursor->base.cursor = cursor->base.mask = NULL;     // they were one of the looks: don't free them twice
    actor_cursor_simple_deinit(&cursor->base);
}

actor_cursor_stateful_t* actor_cursor_stateful_new(
    actor_composite_t* parent,
    const actor_cursor_set_t* set,
    uint16_t released,
    uint16_t clicked,
    uint16_t busy
) {
    actor_cursor_stateful_t* cursor = malloc(sizeof(*cursor));
    if (!cursor) { errno = ENOMEM; goto error; }
    if (!actor_cursor_stateful_init(cursor, set, released, clicked, busy)) {
        actor_cursor_stateful_deinit(cursor);
        free(cursor);
        errno = ENOMEM;
        goto error;
    }
    actor_set_parent(&cursor->base.base, parent);
    return cursor;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_cursor_stateful_free(actor_cursor_stateful_t* cursor) {
    actor_free((actor_t*)cursor);
}

void actor_cursor_stateful_set_busy(actor_cursor_stateful_t* cursor, bool busy) {
    assert(cursor);
    cursor->busy = busy;
    refresh(cursor);
}
