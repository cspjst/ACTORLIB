/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * an orbit, a move handler (actor_mover_t) for a parent: its children turn round it, evenly spaced
 * + the centre is the parent's bounds.point: move the parent and the ring goes with it
 * + child i of n sits at angle step x tick + i x 256 / n, BAM8, radius pixels out, each moved with actor_move_to,
 *   so anything below a child goes with it
 * + the maths is FXPLIB's: fxp_cos, fxp_sin and fxp_mul, live, no table; positions are whole pixels
 * + one radius both ways, no aspect correction: a tall ellipse on a 4:3 monitor
 * @note set it on the parent: actor_set_mover(ring, &orbit.base); one orbit can drive many parents
 */
#ifndef ACTOR_ORBIT_H
#define ACTOR_ORBIT_H

#include <stdint.h>

#include "actor.h"
#include "../include/FXP/fxp_types.h"

typedef struct {
    actor_mover_t base;
    uint16_t    radius;         // pixels
    fxp_bam8_t  step;           // BAM8 a frame: 1 is a turn in 256 frames, clockwise on screen
} actor_orbit_t;

/**
 * an orbit of radius pixels, turning step BAM8 a frame
 */
void actor_orbit_init(actor_orbit_t* orbit, uint16_t radius, fxp_bam8_t step);

#endif
