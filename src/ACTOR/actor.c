/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "actor.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/DSA/dsa_dynamic_array.h"

// actor_deinit, with the signature the ftable needs
static void actor_deinit_op(actor_component_t* c) {
    actor_deinit((actor_t*)c);
}

static const actor_ftable_t ACTOR_FTABLE_DEFAULT = { { actor_deinit_op }, actor_base_paint, actor_base_update };
static const gfx_rect_t NO_BOUNDS;            // all zero: Watcom has no compound literal for this union

void actor_base_paint(actor_t* actor) {
    (void)actor;
}

// the children are kept in order of z, highest first, so one pass does
void actor_paint(actor_t* actor) {
    assert(actor);
    actor_component_t** child = actor->base.children.at;
    size_t n = actor->base.children.size;
    for (; n && ((actor_t*)*child)->z > actor->z; --n) actor_paint((actor_t*)*child++);
    if (actor->visible) ACTOR_FTABLE(actor)->paint(actor);
    for (; n; --n) actor_paint((actor_t*)*child++);
}

void actor_base_update(actor_t* actor, uint16_t tick) {
    assert(actor);
    if (actor->mover) actor->mover->move(actor->mover, actor, tick);
    dsa_dynamic_array_for_each(actor_component_t*, child, actor->base.children)
        actor_update((actor_t*)*child, tick);
}

void actor_set_mover(actor_t* actor, const actor_mover_t* mover) {
    assert(actor);
    actor->mover = mover;
}

// once an actor takes the event nothing here looks at the tree again, as its handler may have changed it
bool actor_send_event(actor_t* actor, const actor_event_t* event) {
    assert(actor && event);
    const actor_event_handler_t* handler = actor->event_handler;
    if (handler && actor->visible && handler->handle(handler, actor, event)) return true;
    for (size_t n = actor->base.children.size; n; --n)      // the last is on top
        if (actor_send_event((actor_t*)actor->base.children.at[n - 1], event)) return true;
    return false;
}

void actor_set_event_handler(actor_t* actor, const actor_event_handler_t* handler) {
    assert(actor);
    actor->event_handler = handler;
}

void actor_set_parent(actor_t* actor, actor_composite_t* parent) {
    assert(actor);
    actor_component_set_parent((actor_component_t*)actor, parent);      // goes last, on top
    if (!parent) return;
    actor_component_t** at = parent->children.at;
    size_t i = parent->children.size - 1;
    for (; i && ((actor_t*)at[i - 1])->z < actor->z; --i) at[i] = at[i - 1];    // over it go those nearer the top
    at[i] = (actor_component_t*)actor;
}

void actor_set_z(actor_t* actor, uint16_t z) {
    assert(actor);
    actor->z = z;
    actor_component_t* parent = actor->base.base.parent;
    if (parent) actor_set_parent(actor, (actor_composite_t*)parent);
}

void actor_move_by(actor_t* actor, int16_t dx, int16_t dy) {
    assert(actor);
    actor->bounds.point.x += dx;
    actor->bounds.point.y += dy;
    dsa_dynamic_array_for_each(actor_component_t*, child, actor->base.children)
        actor_move_by((actor_t*)*child, dx, dy);
}

void actor_move_to(actor_t* actor, int16_t x, int16_t y) {
    assert(actor);
    actor_move_by(actor, x - (int16_t)actor->bounds.point.x, y - (int16_t)actor->bounds.point.y);
}

void actor_init(actor_t* actor, const actor_ftable_t* ftable) {
    assert(actor);
    actor_composite_init(&actor->base, (const actor_component_ftable_t*)(ftable ? ftable : &ACTOR_FTABLE_DEFAULT));
    actor->mover = NULL;
    actor->event_handler = NULL;
    actor->z = ACTOR_Z_DEFAULT;
    actor->visible = true;
    actor->bounds = NO_BOUNDS;
}

void actor_deinit(actor_t* actor) {
    assert(actor);
    actor_composite_deinit(&actor->base);
}

actor_t* actor_new(actor_composite_t* parent) {
    actor_t* actor = malloc(sizeof(*actor));
    if (!actor) { errno = ENOMEM; goto error; }
    actor_init(actor, NULL);
    actor_set_parent(actor, parent);
    return actor;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_free(actor_t* actor) {
    actor_component_free((actor_component_t*)actor);
}
