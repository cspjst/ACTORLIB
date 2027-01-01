/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "actor_composite.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/DSA/dsa_dynamic_array.h"

static void composite_deinit_op(actor_component_t* c) {
    actor_composite_deinit((actor_composite_t*)c);
}

static const actor_component_ftable_t ACTOR_COMPONENT_FTABLE = { actor_component_deinit };
static const actor_component_ftable_t ACTOR_COMPOSITE_FTABLE = { composite_deinit_op };

// take child out of its parent's children, keeping the others' order: they are drawn in it
static void unparent(actor_component_t* child) {
    actor_composite_t* parent = (actor_composite_t*)child->parent;
    dsa_dynamic_array_erase(parent->children, dsa_dynamic_array_find(parent->children, child));
    child->parent = NULL;
}

void actor_component_init(actor_component_t* c, const actor_component_ftable_t* ftable) {
    assert(c);
    c->ftable = ftable ? ftable : &ACTOR_COMPONENT_FTABLE;
    c->parent = NULL;
}

void actor_component_deinit(actor_component_t* c) {
    assert(c && !c->parent);
    c->ftable = NULL;                       // a second deinit, or a call through ftable, now fails at once
}

actor_component_t* actor_component_new(actor_composite_t* parent) {
    actor_component_t* c = malloc(sizeof(*c));
    if (!c) { errno = ENOMEM; goto error; }
    actor_component_init(c, NULL);
    actor_component_set_parent(c, parent);
    return c;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_component_free(actor_component_t* c) {
    if (!c) return;
    if (c->parent) unparent(c);             // freed on its own: off its parent first
    c->ftable->deinit(c);
    free(c);
}

void actor_composite_init(actor_composite_t* c, const actor_component_ftable_t* ftable) {
    assert(c);
    actor_component_init(&c->base, ftable ? ftable : &ACTOR_COMPOSITE_FTABLE);
    c->children.at = NULL;
    c->children.size = c->children.capacity = 0;
}

void actor_composite_deinit(actor_composite_t* c) {
    actor_component_t* child;
    assert(c && !c->base.parent);
    while (dsa_dynamic_array_pop_back(c->children, &child)) {   // last first: nothing shifts
        child->parent = NULL;               // already off the array: don't search the array being emptied
        actor_component_free(child);        // its own deinit, and so its children's, then free
    }
    dsa_dynamic_array_free(c->children);
    actor_component_deinit(&c->base);
}

actor_composite_t* actor_composite_new(actor_composite_t* parent) {
    actor_composite_t* c = malloc(sizeof(*c));
    if (!c) { errno = ENOMEM; goto error; }
    actor_composite_init(c, NULL);
    actor_component_set_parent(&c->base, parent);
    return c;

error:
    perror(__FUNCTION__);
    return NULL;
}

void actor_composite_free(actor_composite_t* c) {
    actor_component_free((actor_component_t*)c);
}

void actor_component_set_parent(actor_component_t* child, actor_composite_t* parent) {
    assert(child);
    for (actor_component_t* up = (actor_component_t*)parent; up; up = up->parent)
        assert(up != child);                // no loops: parent is not child, nor below it
    if (child->parent) unparent(child);
    if (parent) {
        dsa_dynamic_array_push_back(parent->children, child);
        child->parent = &parent->base;
    }
}
