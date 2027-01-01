/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_event_key.h"

#include <assert.h>

#include "../include/BIOS/bios_keyboard_handler.h"

void actor_event_key_init(actor_event_key_t* event_key, bios_keyboard_scan_code_t key, uint16_t button) {
    assert(event_key);
    event_key->key = key;
    event_key->button = button;
    event_key->is_down = false;
}

void actor_event_key_send(actor_event_key_t* event_key, actor_t* root, const actor_t* cursor) {
    actor_event_t event;
    bool is_down = bios_is_key_down(event_key->key);
    if (is_down == event_key->is_down) return;      // most frames
    event_key->is_down = is_down;
    event.type = is_down ? ACTOR_EVENT_PRESS : ACTOR_EVENT_RELEASE;
    event.button = event_key->button;
    event.pos = cursor->bounds.point;
    actor_send_event(root, &event);
}
