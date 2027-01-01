/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * constrainers: rules for where an actor may go, such as staying on the screen
 * a mover works out where the actor wants to be, a constrainer corrects it, then the actor is moved there
 * + the mover holds the constrainer, so an actor can be limited while one mover has it, and free with another
 * + the limits are applied before anything is drawn, so the blits stay fast: they don't clip, and needn't
 * + actor_constrainer_t is the interface, actor_constrainer_stop_t the first of its kind: it stops at the edges
 * @note the idea is from the author's RETROLIB, src/SIM: sim_constraints_t holds the limits, and a
 *  sim_kinetic_constrainer function, passed to the update, applies them
 */
#ifndef ACTOR_CONSTRAINER_H
#define ACTOR_CONSTRAINER_H

#include <stdint.h>

#include "../GFX/gfx.h"

// what constrain changed: 0 for nothing, or either or both of these, e.g. to know which way to bounce
#define ACTOR_CONSTRAINED_X     0x0001
#define ACTOR_CONSTRAINED_Y     0x0002

/**
 * a rule for positions: takes where an actor wants to be, and changes it to where it may be
 * + to make one, extend this with its limits, base first, and point base.constrain at your function: see
 *   actor_constrainer_stop_t
 * + one can serve many actors, so it is const: keep nothing about one actor in it
 * + positions may have gone off the left or the top, so constrain reads x and y as signed: 65535 is -1
 */
typedef struct actor_constrainer_t actor_constrainer_t;
struct actor_constrainer_t {
    uint16_t (*constrain)(const actor_constrainer_t* constrainer, gfx_point_t* pos);
};

/**
 * correct pos as constrainer's rule says
 * @return 0 if pos was allowed, else ACTOR_CONSTRAINED_X, ACTOR_CONSTRAINED_Y, or both
 */
static inline uint16_t actor_constrain(const actor_constrainer_t* constrainer, gfx_point_t* pos) {
    return constrainer->constrain(constrainer, pos);
}

/**
 * stop at the edges of a rectangle: a position outside it becomes the nearest one inside
 * + the limits are for an actor's pos, not for its picture: leave room for the picture, which must be wholly on
 *   the screen. All four are allowed positions
 */
typedef struct {
    actor_constrainer_t base;
    int16_t left;
    int16_t top;
    int16_t right;
    int16_t bottom;
} actor_constrainer_stop_t;

/**
 * a constrainer that keeps positions from left, top to right, bottom, those included
 * @warn left must not be more than right, nor top more than bottom (asserted)
 */
void actor_constrainer_stop_init(actor_constrainer_stop_t* stop, int16_t left, int16_t top, int16_t right,
                                 int16_t bottom);

#endif
