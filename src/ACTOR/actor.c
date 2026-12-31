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

// the base must be first, or freeing through a component pointer frees the wrong address
typedef char actor_base_is_first[offsetof(actor_t, base) == 0 ? 1 : -1];
typedef char actor_ops_base_is_first[offsetof(actor_ops_t, base) == 0 ? 1 : -1];

static void actor_deinit_op(actor_component_t* c) {
    actor_deinit((actor_t*)c);
}

static const actor_ops_t ACTOR_OPS_DEFAULT = { { actor_deinit_op }, actor_base_paint };
static const gfx_rect_t NO_BOUNDS;            // all zero: Watcom has no compound literal for this union

void actor_base_paint(actor_t* actor) {
    assert(actor);
    dsa_dynamic_array_for_each(actor_component_t*, child, actor->base.children)
        actor_paint((actor_t*)*child);
}

void actor_init(actor_t* actor, const actor_ops_t* ops) {
    assert(actor);
    actor_composite_init(&actor->base, (const actor_component_ops_t*)(ops ? ops : &ACTOR_OPS_DEFAULT));
    actor->x = 0;
    actor->y = 0;
    actor->z = 0;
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
    actor_component_set_parent((actor_component_t*)actor, parent);
    return actor;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_free(actor_t* actor) {
    actor_component_free((actor_component_t*)actor);
}
