/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "actor_orbit.h"

#include <assert.h>

#include "../include/DSA/dsa_dynamic_array.h"
#include "../include/FXP/fxp_constants.h"
#include "../include/FXP/fxp_operators.h"
#include "../include/FXP/fxp_parts.h"
#include "../include/FXP/fxp_trigonometry.h"

static void orbit_move(const actor_mover_t* mover, actor_t* actor, uint16_t tick) {
    const actor_orbit_t* orbit = (const actor_orbit_t*)mover;
    fxp16_t r = FXP_FIX_INT(orbit->radius);
    fxp_bam8_t turn = (fxp_bam8_t)(orbit->step * tick);
    uint16_t n = (uint16_t)actor->base.children.size;
    for (uint16_t i = 0; i < n; ++i) {
        fxp_bam8_t a = (fxp_bam8_t)(turn + (i * 256u) / n);
        actor_move_to(
            (actor_t*)actor->base.children.at[i],
            (int16_t)actor->bounds.point.x + fxp_part_whole(fxp_mul(r, fxp_cos(a))),
            (int16_t)actor->bounds.point.y + fxp_part_whole(fxp_mul(r, fxp_sin(a)))
        );
    }
}

void actor_orbit_init(actor_orbit_t* orbit, uint16_t radius, fxp_bam8_t step) {
    assert(orbit);
    orbit->base.move = orbit_move;
    orbit->radius = radius;
    orbit->step = step;
}
