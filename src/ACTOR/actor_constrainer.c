/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_constrainer.h"

#include <assert.h>

static uint16_t stop_constrain(const actor_constrainer_t* constrainer, gfx_point_t* pos) {
    const actor_constrainer_stop_t* stop = (const actor_constrainer_stop_t*)constrainer;
    int16_t x = (int16_t)pos->x;
    int16_t y = (int16_t)pos->y;
    uint16_t changed = 0;
    if (x < stop->left)        { pos->x = stop->left;   changed = ACTOR_CONSTRAINED_X; }
    else if (x > stop->right)  { pos->x = stop->right;  changed = ACTOR_CONSTRAINED_X; }
    if (y < stop->top)         { pos->y = stop->top;    changed |= ACTOR_CONSTRAINED_Y; }
    else if (y > stop->bottom) { pos->y = stop->bottom; changed |= ACTOR_CONSTRAINED_Y; }
    return changed;
}

void actor_constrainer_stop_init(actor_constrainer_stop_t* stop, int16_t left, int16_t top, int16_t right,
                                 int16_t bottom) {
    assert(stop && left <= right && top <= bottom);
    stop->base.constrain = stop_constrain;
    stop->left = left;
    stop->top = top;
    stop->right = right;
    stop->bottom = bottom;
}
