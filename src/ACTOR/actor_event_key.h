/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * a key's events: lets a key, such as Space, do the work of a mouse button
 * + the key sends the same ACTOR_EVENT_PRESS and ACTOR_EVENT_RELEASE as the button would, so the actors can't tell
 * + holding the key is one press, however long, and not a stream of them as when typing
 * + with actor_mover_keyboard_t to move the cursor, a program can be used without a mouse
 * @warn BIOSLIB's keyboard handler must be installed: see bios_keyboard_handler.h
 */
#ifndef ACTOR_EVENT_KEY_H
#define ACTOR_EVENT_KEY_H

#include <stdbool.h>
#include <stdint.h>

#include "actor.h"
#include "../include/BIOS/bios_keyboard_scan_codes.h"

typedef struct {
    bios_keyboard_scan_code_t key;
    uint16_t    button;         // the button it does the work of
    bool        is_down;        // as it was at the last call
} actor_event_key_t;

/**
 * make key do the work of button, e.g. SCAN_SPACE and ACTOR_BUTTON_LEFT
 */
void actor_event_key_init(actor_event_key_t* event_key, bios_keyboard_scan_code_t key, uint16_t button);

/**
 * send root an event if the key has gone down or come up since the last call
 * + it happens where cursor is, its bounds.point
 * @note call it once a frame, before actor_update
 * @note a key that goes down and up again between two calls is missed, but even a quick tap lasts a few frames
 */
void actor_event_key_send(actor_event_key_t* event_key, actor_t* root, const actor_t* cursor);

#endif
