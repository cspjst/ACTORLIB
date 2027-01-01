/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * an actor, actor_t, keeps the position and appearance of one interactive element on the stage: a card, a pile, a cursor
 * + position pos, a gfx_point_t in screen pixels: pos.x, pos.y, or pos.u packed, as the blits and blocks take it
 *   fractional motion belongs to whatever moves the actor, which writes whole pixels here
 * + z and bounds: z is not used yet (painting goes by child order), bounds are for hit testing
 * + an actor is a composite (actor_composite.h): it can hold actors, and owns them, so a pile holds its cards
 * + paint is virtual: actor_paint calls the type's paint; the default, actor_base_paint, paints the children in order,
 *   so a child paints over its parent, and the last child is on top
 * + update is virtual, once a frame: the default, actor_base_update, runs the actor's mover, if it has one, then
 *   updates the children; a mover is borrowed and can be shared, so it works from the tick, not from state it steps
 * + moving an actor moves its children with it: actor_move_by / _to
 * + a type extends actor_t, and its ftable extends actor_ftable_t, each with its base first
 * + errors: _new returns NULL and sets errno
 * @warn an actor's children must be actors: actor_base_paint calls each one's paint
 * @note a type, e.g. a card:
 *  typedef struct { actor_t base; gfx_slice_t* face; } card_t;
 *  card_paint(a):   blit the face at a->pos.u, then actor_base_paint(a) for any children
 *  card_deinit(c):  release what a card owns, then actor_deinit((actor_t*)c)
 *  static const actor_ftable_t CARD_FTABLE = { { card_deinit }, card_paint, actor_base_update };
 *  card_init(c):    actor_init(&c->base, &CARD_FTABLE), then the card's own fields
 *  card_new(parent): malloc, card_init, then actor_component_set_parent((actor_component_t*)c, parent)
 *  card_free(c):    actor_free((actor_t*)c)
 */
#ifndef ACTOR_H
#define ACTOR_H

#include <stdint.h>

#include "actor_composite.h"


#include "../GFX/gfx.h"

typedef struct actor_t actor_t;

/**
 * an actor's ftable extends the component's: deinit first, so the composite code still sees its own table
 * a type overrides paint or update by giving its own table, e.g.
 *  static const actor_ftable_t CARD_FTABLE = { { card_deinit }, card_paint, actor_base_update };
 */
typedef struct {
    actor_component_ftable_t base;
    void (*paint)(actor_t* actor);
    void (*update)(actor_t* actor, uint16_t tick);
} actor_ftable_t;

/**
 * a move handler: each frame, through actor_base_update, it moves the actor it is set on, or that actor's children
 * a type extends it with its settings, base first, e.g. actor_orbit_t (actor_orbit.h)
 * @note const and borrowed: one mover can drive many actors, so it works out positions from the tick, a frame count
 */
typedef struct actor_mover_t actor_mover_t;
struct actor_mover_t {
    void (*move)(const actor_mover_t* mover, actor_t* actor, uint16_t tick);
};

struct actor_t {
    actor_composite_t base;     // an actor can hold actors: a pile holds its cards
    gfx_point_t pos;            // screen pixels
    uint16_t    z;
    gfx_rect_t  bounds;
    const actor_mover_t* mover; // borrowed, maybe shared; NULL for none
};

// an actor's ftable: base.base.ftable points at an actor_ftable_t
#define ACTOR_FTABLE(a)    ((const actor_ftable_t*)(a)->base.base.ftable)

/**
 * paint actor, through its type's paint: the virtual call
 */
static inline void actor_paint(actor_t* actor) {
    ACTOR_FTABLE(actor)->paint(actor);
}

/**
 * the default paint, and what an override calls as super: paints the children, in order, each through its own paint
 * @warn an actor's children must be actors
 */
void actor_base_paint(actor_t* actor);

/**
 * update actor for frame tick, through its type's update: the virtual call
 * @note call it once a frame on the root, with a tick that counts the frames
 */
static inline void actor_update(actor_t* actor, uint16_t tick) {
    ACTOR_FTABLE(actor)->update(actor, tick);
}

/**
 * the default update, and what an override calls as super: runs the actor's mover, if any, then updates the children
 */
void actor_base_update(actor_t* actor, uint16_t tick);

/**
 * set the mover that actor_base_update runs for actor; NULL for none
 * @note the mover is borrowed: keep it while any actor uses it
 */
void actor_set_mover(actor_t* actor, const actor_mover_t* mover);

/**
 * move actor, and every actor below it, by dx, dy pixels
 */
void actor_move_by(actor_t* actor, int16_t dx, int16_t dy);

/**
 * move actor to x, y, and every actor below it by the same amount
 */
void actor_move_to(actor_t* actor, int16_t x, int16_t y);

/**
 * an actor at 0, 0, z 0, with empty bounds and no children, unregistered
 * NULL ftable gives the plain actor's: actor_deinit, actor_base_paint and actor_base_update; no mover
 * @note a type that extends actor_t passes its own actor_ftable_t
 */
void actor_init(actor_t* actor, const actor_ftable_t* ftable);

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

#endif
