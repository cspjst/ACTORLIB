/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_mover_keyboard.h"

#include <assert.h>

#include "../include/BIOS/bios_keyboard_handler.h"

static void keyboard_move(const actor_mover_t* mover, actor_t* actor, uint16_t tick) {
    const actor_mover_keyboard_t* keyboard = (const actor_mover_keyboard_t*)mover;
    gfx_point_t pos = actor->bounds.point;
    (void)tick;                             // the keys are down or they aren't, whatever the frame
    if (bios_is_key_down(keyboard->left)) pos.x -= keyboard->dx;
    if (bios_is_key_down(keyboard->right)) pos.x += keyboard->dx;
    if (bios_is_key_down(keyboard->up)) pos.y -= keyboard->dy;
    if (bios_is_key_down(keyboard->down)) pos.y += keyboard->dy;
    if (pos.u == actor->bounds.point.u) return;     // most frames
    actor_constrain(keyboard->constrainer, &pos);
    actor_move_to(actor, (int16_t)pos.x, (int16_t)pos.y);
}

void actor_mover_keyboard_init(
    actor_mover_keyboard_t* keyboard,
    const actor_constrainer_t* constrainer,
    int16_t dx,
    int16_t dy
) {
    assert(keyboard && constrainer);
    keyboard->base.move = keyboard_move;
    keyboard->constrainer = constrainer;
    keyboard->dx = dx;
    keyboard->dy = dy;
    keyboard->left = SCAN_LEFT;
    keyboard->right = SCAN_RIGHT;
    keyboard->up = SCAN_UP;
    keyboard->down = SCAN_DOWN;
}
