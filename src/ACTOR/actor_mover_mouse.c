/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_mover_mouse.h"

#include <assert.h>

#include "../include/MOUSE/mouse_services.h"

static void mouse_move(const actor_mover_t* mover, actor_t* actor, uint16_t tick) {
    const actor_mover_mouse_t* mouse = (const actor_mover_mouse_t*)mover;
    mouse_position_and_button_status_t status;
    gfx_point_t pos;
    (void)tick;                             // the mouse is where it is, whatever the frame
    mouse_get_position_and_button_status(&status);
    pos.x = status.x;
    pos.y = status.y;
    if (mouse->constrainer) actor_constrain(mouse->constrainer, &pos);
    actor_move_to(actor, (int16_t)pos.x, (int16_t)pos.y);
}

void actor_mover_mouse_init(actor_mover_mouse_t* mouse, const actor_constrainer_t* constrainer) {
    assert(mouse);
    mouse->base.move = mouse_move;
    mouse->constrainer = constrainer;
}
