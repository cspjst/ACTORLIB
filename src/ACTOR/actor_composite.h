/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * Provides a parent-child relationship management system for game entities
 * + a parent owns its children: freeing a composite frees every child below it, children first
 * + children register themselves: a _new given a parent adds the new object to it
 * + teardown is virtual: each type's ops->deinit releases what that type owns, then calls its base's deinit
 * + the base is the first member at every level, so a pointer to any type is a pointer to its component
 * + children keep their order: add appends, remove closes the gap
 * @warn only an object from a _new may be added to a parent: the parent frees it
 * @note a subclass, e.g. a pile of cards:
 *  typedef struct { actor_composite_t base; ... } pile_t;
 *  pile_deinit(c):  release what a pile owns, then actor_composite_deinit((actor_composite_t*)c)
 *  static const actor_component_ops_t PILE_OPS = { pile_deinit };
 *  pile_init(p):    actor_composite_init(&p->base, &PILE_OPS), then the pile's own fields
 *  pile_new(parent): malloc, pile_init, then if (parent) actor_composite_add(parent, (actor_component_t*)p)
 *  pile_free(p):    actor_component_free((actor_component_t*)p)
 */
#ifndef ACTOR_COMPOSITE_H
#define ACTOR_COMPOSITE_H

#include <stddef.h>

#include "../include/DSA/dsa_dynamic_array.h"

typedef struct actor_component_t actor_component_t;

typedef struct {
    void (*deinit)(actor_component_t* c);   // release what the type owns, then its base's deinit; never free(c)
} actor_component_ops_t;

struct actor_component_t {
    const actor_component_ops_t* ops;
    actor_component_t* parent;              // NULL at the root; set only by actor_composite_add and _remove
};

typedef struct {
    actor_component_t**  at;
    size_t  size;
    size_t  capacity;
} actor_component_array_t;

typedef struct {
    actor_component_t base;
    actor_component_array_t children;       // zeroed by actor_composite_init
} actor_composite_t;

/**
 * a component with ops, unregistered; NULL ops gives the plain component's, which own nothing
 */
void actor_component_init(actor_component_t* c, const actor_component_ops_t* ops);

/**
 * the plain component owns nothing, so this only marks c as torn down
 * @warn c must not be registered: free it instead, or remove it from its parent first
 */
void actor_component_deinit(actor_component_t* c);

/**
 * a plain component from the heap, added to parent unless parent is NULL
 * @return the component, or NULL and errno set
 */
actor_component_t* actor_component_new(actor_composite_t* parent);

/**
 * free c whatever its type: removed from its parent, then ops->deinit, then free
 * @note accepts NULL
 */
void actor_component_free(actor_component_t* c);

/**
 * an empty composite with ops, unregistered; NULL ops gives the plain composite's
 */
void actor_composite_init(actor_composite_t* c, const actor_component_ops_t* ops);

/**
 * free every child, last first, each through its own deinit, then the child array
 * @warn c must not be registered: free it instead, or remove it from its parent first
 */
void actor_composite_deinit(actor_composite_t* c);

/**
 * an empty composite from the heap, added to parent unless parent is NULL
 * @return the composite, or NULL and errno set
 */
actor_composite_t* actor_composite_new(actor_composite_t* parent);

/**
 * free c and everything below it
 * @note accepts NULL
 */
void actor_composite_free(actor_composite_t* c);

/**
 * append child to parent's children and make parent its parent
 * @warn child must be unregistered: remove it from its old parent first
 * @note asserts if the child array can't grow (DSALIB's push_back)
 */
void actor_composite_add(actor_composite_t* parent, actor_component_t* child);

/**
 * take child out of parent's children, keeping the others' order; parent no longer owns it
 * @return child, or NULL if it isn't one of parent's
 */
actor_component_t* actor_composite_remove(actor_composite_t* parent, actor_component_t* child);

#endif
