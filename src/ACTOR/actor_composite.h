/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * the ownership tree under every actor: a component has a parent, a composite is a component with children
 * + a parent owns its children: freeing a composite frees every child below it, children first
 * + children register themselves: a _new given a parent adds the new object to it
 * + teardown is virtual: each type's ftable->deinit releases what that type owns, then calls its base's deinit
 * + the base is the first member at every level, so a pointer to any type is a pointer to its component
 * + one call moves a child, as setParent in Qt: actor_component_set_parent, and children keep their order
 * + errors: _new returns NULL and sets errno; a child array that can't grow asserts (DSALIB's push_back)
 * @warn only an object from a _new may be given a parent: the parent frees it
 * @note a subclass, e.g. a pile of cards:
 *  typedef struct { actor_composite_t base; ... } pile_t;
 *  pile_deinit(c):  release what a pile owns, then actor_composite_deinit((actor_composite_t*)c)
 *  static const actor_component_ftable_t PILE_FTABLE = { pile_deinit };
 *  pile_init(p):    actor_composite_init(&p->base, &PILE_FTABLE), then the pile's own fields
 *  pile_new(parent): malloc, pile_init, then actor_component_set_parent((actor_component_t*)p, parent)
 *  pile_free(p):    actor_component_free((actor_component_t*)p)
 */
#ifndef ACTOR_COMPOSITE_H
#define ACTOR_COMPOSITE_H

#include <stddef.h>

typedef struct actor_component_t actor_component_t;

typedef struct {
    void (*deinit)(actor_component_t* c);   // release what the type owns, then its base's deinit; never free(c)
} actor_component_ftable_t;

struct actor_component_t {
    const actor_component_ftable_t* ftable;
    actor_component_t* parent;              // NULL at the root; set only by actor_component_set_parent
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
 * a component with ftable, unregistered; NULL ftable gives the plain component's, which own nothing
 */
void actor_component_init(actor_component_t* c, const actor_component_ftable_t* ftable);

/**
 * the plain component owns nothing, so this only marks c as torn down
 * @warn c must have no parent: free it instead, or set its parent to NULL first
 */
void actor_component_deinit(actor_component_t* c);

/**
 * a plain component from the heap, added to parent unless parent is NULL
 * @return the component, or NULL and errno set
 */
actor_component_t* actor_component_new(actor_composite_t* parent);

/**
 * free c whatever its type: removed from its parent, then ftable->deinit, then free
 * @note accepts NULL
 */
void actor_component_free(actor_component_t* c);

/**
 * an empty composite with ftable, unregistered; NULL ftable gives the plain composite's
 */
void actor_composite_init(actor_composite_t* c, const actor_component_ftable_t* ftable);

/**
 * free every child, last first, each through its own deinit, then the child array
 * @warn c must have no parent: free it instead, or set its parent to NULL first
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
 * make parent own child, as setParent in Qt: child leaves its old parent, if any, and goes last in parent's
 * children, on top; the other children keep their order
 * NULL parent leaves child unowned: the caller frees it
 * @note the same parent again moves child to the top
 * @warn only an object from a _new may be given a parent: the parent frees it
 * @warn parent must not be child, or below it (asserted)
 * @note asserts if the child array can't grow (DSALIB's push_back)
 */
void actor_component_set_parent(actor_component_t* child, actor_composite_t* parent);

#endif
