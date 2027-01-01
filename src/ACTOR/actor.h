/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * actors: the things on the stage, such as a card, a pile of cards or a cursor
 * an actor has a place on the screen, can hold other actors, and is painted and updated once a frame
 * + actor_t is the actor, actor_ftable_t the functions a type can replace, actor_mover_t a way of moving
 * + the actors form a tree (actor_composite.h): a parent owns its children, and moving, painting, updating or freeing
 *   it does the same to them
 * + painting goes parent first, then the children in order, so a child covers its parent and the last is on top
 * + each frame: actor_update the root with a count of frames, then actor_paint it
 * + errors: _new returns NULL and sets errno
 * @warn an actor's children must all be actors: they are painted, updated and moved as actors
 * @note docs/inheritance-explainer.md explains how one type extends another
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
 * the function table for a type of actor: what makes a card paint as a card and a cursor as a cursor
 * it has the component's table first, so the ownership tree finds deinit without knowing about painting
 * + deinit, in base: release what the type owns, then call the parent type's deinit
 * + paint: draw the actor at its pos, then call the parent type's paint, which paints the children on top
 * + update: once a frame, whatever the type does over time, then call the parent type's update
 * + make one static const table per type, in the order deinit, paint, update. Give your own function where the type
 *   differs, and the parent type's where it doesn't; every slot must be filled, e.g.
 *  static const actor_ftable_t CARD_FTABLE = { { card_deinit }, card_paint, actor_base_update };
 */
typedef struct {
    actor_component_ftable_t base;                      // { deinit }, called when the actor is freed
    void (*paint)(actor_t* actor);                      // called by actor_paint
    void (*update)(actor_t* actor, uint16_t tick);      // called by actor_update
} actor_ftable_t;

/**
 * a move handler: how an actor moves, kept apart from what it is, so any actor can be given any movement
 * each frame actor_base_update calls move with the actor it is set on; it can move that actor, or its children
 * + to make one, extend this with its settings, base first, and point base.move at your function: see
 *   actor_orbit_t (actor_orbit.h). Set it with actor_set_mover
 * + one mover can drive many actors, so it is const: work out each position from tick, a count of frames, rather
 *   than keeping anything about one actor in the mover
 * + move actors with actor_move_by or _to, so that their children go too
 * @warn borrowed, not owned: keep the mover for as long as any actor uses it
 */
typedef struct actor_mover_t actor_mover_t;
struct actor_mover_t {
    void (*move)(const actor_mover_t* mover, actor_t* actor, uint16_t tick);
};

/**
 * one thing on the stage: where it is, and how it moves. What it looks like is up to its type
 * the base of every type you can see. A plain one draws nothing itself, but is useful as a group: give it children,
 * then move, paint or free them all at once
 * + to make a type of your own, put actor_t first in yours and name it base, then add what it needs, e.g. its art
 * + pos is a place on the screen, not an offset from the parent
 * + to move an actor use actor_move_by or _to: writing pos moves the actor but leaves its children behind
 * + moving an actor does not move its bounds
 */
struct actor_t {
    actor_composite_t base;     // an actor can hold actors: a pile holds its cards
    gfx_point_t pos;            // screen pixels
    uint16_t    z;              // not used yet: children are painted in order
    gfx_rect_t  bounds;         // not used yet: meant for hit testing
    const actor_mover_t* mover; // borrowed, maybe shared; NULL for none
};

// actor a's function table: the component keeps the pointer, and every actor's points at an actor_ftable_t
#define ACTOR_FTABLE(a)    ((const actor_ftable_t*)(a)->base.base.ftable)

/**
 * paint actor as its type does, and everything below it
 * @note call it once a frame on the root, after actor_update
 */
static inline void actor_paint(actor_t* actor) {
    ACTOR_FTABLE(actor)->paint(actor);
}

/**
 * the plain actor's paint: paint each child in order, as its own type does
 * @note for a type's ftable, or for the type's own paint to call when it has drawn itself
 */
void actor_base_paint(actor_t* actor);

/**
 * update actor as its type does, and everything below it, for frame number tick
 * @note call it once a frame on the root, before actor_paint
 */
static inline void actor_update(actor_t* actor, uint16_t tick) {
    ACTOR_FTABLE(actor)->update(actor, tick);
}

/**
 * the plain actor's update: run the actor's mover, if it has one, then update each child in order, as its own type does
 * @note for a type's ftable, or for the type's own update to call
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
 * set up an actor at 0, 0, with no parent, children or mover, z 0 and empty bounds
 * @param ftable the type's function table, or NULL for a plain actor
 * @note for a type's own _init to call first; for a plain actor use actor_new
 */
void actor_init(actor_t* actor, const actor_ftable_t* ftable);

/**
 * free everything below actor, but not actor itself
 * @note for a type's own deinit to call last; to free an actor use actor_free
 * @warn actor must have no parent: free it instead, or set its parent to NULL first
 */
void actor_deinit(actor_t* actor);

/**
 * a plain actor from the heap, e.g. the root, or a group
 * @param parent owns and frees the actor; NULL for none, and then you free it
 * @return the actor, or NULL and errno set
 */
actor_t* actor_new(actor_composite_t* parent);

/**
 * free actor, whatever its type, and everything below it; it leaves its parent first, if it has one
 * @note accepts NULL
 */
void actor_free(actor_t* actor);

#endif
