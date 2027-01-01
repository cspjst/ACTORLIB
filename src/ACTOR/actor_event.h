/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * an event: something that happened, such as a click, for the actor it concerns
 * + it is named for what happened and not for the device, so Space can send the same press as the left button
 * + what an actor does about it is up to its handler, actor_event_handler_t: see actor.h
 * + send one with actor_send_event, or let actor_event_mouse.h and actor_event_key.h send them for you
 * @note docs/event-explainer.md explains events from the beginning
 */
#ifndef ACTOR_EVENT_H
#define ACTOR_EVENT_H

#include <stdint.h>

#include "../GFX/gfx.h"

// type: what happened
#define ACTOR_EVENT_PRESS       0       // a button went down
#define ACTOR_EVENT_RELEASE     1       // and came up
#define ACTOR_EVENT_USER        0x0100  // yours start here: ACTOR_EVENT_USER, ACTOR_EVENT_USER + 1...

// button: numbered as the mouse driver does
#define ACTOR_BUTTON_LEFT       0
#define ACTOR_BUTTON_RIGHT      1
#define ACTOR_BUTTON_MIDDLE     2

typedef struct {
    uint16_t    type;
    uint16_t    button;     // for a press or a release; in an event of your own, whatever you like
    gfx_point_t pos;        // where on the screen it happened
} actor_event_t;

#endif
