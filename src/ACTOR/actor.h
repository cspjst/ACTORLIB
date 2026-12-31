/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * an actor, actor_t, keeps the position and appearance of one interactive element on the stage: a card, a pile, a cursor
 * + position x, y in fxp16_t 10:6 fixed point, so motion can be fractional; actor_xpos / _ypos round to pixels
 * + z and bounds: z is not used yet (painting goes by child order), bounds are for hit testing
 * + an actor is a composite (actor_composite.h): it can hold actors, and owns them, so a pile holds its cards
 * + paint is virtual: actor_paint calls the type's paint; the default, actor_base_paint, paints the children in order,
 *   so a child paints over its parent, and the last child is on top
 * + a type extends actor_t, and its ops table extends actor_ops_t, each with its base first
 * + errors: _new returns NULL and sets errno
 * @warn an actor's children must be actors: actor_base_paint calls each one's paint
 * @note a type, e.g. a card:
 *  typedef struct { actor_t base; gfx_slice_t* face; } card_t;
 *  card_paint(a):   blit the face at actor_xpos(a), actor_ypos(a), then actor_base_paint(a) for any children
 *  card_deinit(c):  release what a card owns, then actor_deinit((actor_t*)c)
 *  static const actor_ops_t CARD_OPS = { { card_deinit }, card_paint };
 *  card_init(c):    actor_init(&c->base, &CARD_OPS), then the card's own fields
 *  card_new(parent): malloc, card_init, then actor_component_set_parent((actor_component_t*)c, parent)
 *  card_free(c):    actor_free((actor_t*)c)
 */
#ifndef ACTOR_H
#define ACTOR_H

#include <stdint.h>

#include "actor_composite.h"

#include "../include/FXP/fxp_types.h"
#include "../include/FXP/fxp_conversions.h"

#include "../GFX/gfx.h"

typedef struct actor_t actor_t;

/**
 * an actor's ops extend the component's: deinit first, so the composite code still sees its own table
 * a type overrides paint by giving its own table, e.g.
 *  static const actor_ops_t CARD_OPS = { { card_deinit }, card_paint };
 */
typedef struct {
    actor_component_ops_t base;
    void (*paint)(actor_t* actor);
} actor_ops_t;

struct actor_t {
    actor_composite_t base;     // an actor can hold actors: a pile holds its cards
    fxp16_t     x;
    fxp16_t     y;
    uint16_t    z;
    gfx_rect_t  bounds;
};

// an actor's ops table: base.base.ops points at an actor_ops_t
#define ACTOR_OPS(a)    ((const actor_ops_t*)(a)->base.base.ops)

/**
 * paint actor, through its type's paint: the virtual call
 */
static inline void actor_paint(actor_t* actor) {
    ACTOR_OPS(actor)->paint(actor);
}

/**
 * the default paint, and what an override calls as super: paints the children, in order, each through its own paint
 * @warn an actor's children must be actors
 */
void actor_base_paint(actor_t* actor);

/**
 * an actor at 0, 0, z 0, with empty bounds and no children, unregistered
 * NULL ops gives the plain actor's: actor_deinit and actor_base_paint
 * @note a type that extends actor_t passes its own actor_ops_t
 */
void actor_init(actor_t* actor, const actor_ops_t* ops);

/**
 * the plain actor owns nothing of its own, so this frees its children, as actor_composite_deinit
 * @warn actor must have no parent: free it instead, or set its parent to NULL first
 */
void actor_deinit(actor_t* actor);

/**
 * a plain actor from the heap, given to parent unless parent is NULL
 * @return the actor, or NULL and errno set
 */
actor_t* actor_new(actor_composite_t* parent);

/**
 * free actor and everything below it, whatever its type
 * @note accepts NULL
 */
void actor_free(actor_t* actor);

static inline int16_t actor_xpos(actor_t* actor) {
    return fxp_unfix_round(actor->x);
}

static inline int16_t actor_ypos(actor_t* actor) {
    return fxp_unfix_round(actor->y);
}


#endif
