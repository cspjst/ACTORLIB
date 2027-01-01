/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_event_mouse.h"

#include <assert.h>
#include <stddef.h>

#include "../include/DSA/dsa_ring.h"
#include "../include/MOUSE/mouse_constants.h"
#include "../include/MOUSE/mouse_handler.h"

#define RING_SIZE   16                          // a power of 2
#define BUTTONS     3
#define MASK        (MOUSE_EVENT_ALL & ~MOUSE_EVENT_MOVED)

// each is the driver's event mask, MOUSE_EVENT_*: on_button only offers, actor_event_mouse_send only polls
static char slots[RING_SIZE];
static dsa_isr_char_ring_t ring = dsa_ring_make(slots);

// the assembler doesn't know a struct's fields: where head and tail are in ring, and an error here if they move
#define HEAD        4
#define TAIL        6
typedef char head_and_tail_moved[offsetof(dsa_isr_char_ring_t, head) == HEAD
    && offsetof(dsa_isr_char_ring_t, tail) == TAIL ? 1 : -1];

/**
 * the driver calls this, inside its interrupt, when a button goes down or comes up; AX = event mask
 * it is dsa_ring_offer in assembly, as C here would look for our variables on the driver's stack
 */
static void __declspec(naked) __far on_button() {
    __asm {
        .8086
        push    bx
        push    cx
        push    ds
        mov     bx, seg ring
        mov     ds, bx                      ; DS -> our data
        // 1. is there room?
        mov     bx, word ptr ring + TAIL
        mov     cx, bx
        sub     cx, word ptr ring + HEAD    ; CX = how many are in the ring
        cmp     cx, RING_SIZE
        je      FULL
        // 2. put it in, and only then count it
        and     bx, RING_SIZE - 1           ; BX = its slot
        mov     slots[bx], al
        inc     word ptr ring + TAIL
FULL:   pop     ds
        pop     cx
        pop     bx
        retf                                ; to the driver
    }
}

void actor_event_mouse_install() {
    actor_event_mouse_remove();             // so that nothing is offered while the ring is emptied
    ring.head = ring.tail = 0;
    mouse_handler_install(MASK, on_button);
}

void actor_event_mouse_remove() {
    mouse_handler_remove();
    ring.head = ring.tail;
}

void actor_event_mouse_send(actor_t* root, const actor_t* cursor) {
    char mask;
    assert(root && cursor);
    while (dsa_ring_poll(ring, &mask)) {
        uint16_t pressed = MOUSE_EVENT_LEFT_PRESSED;            // then released, and then the next button's two
        for (uint16_t button = 0; button < BUTTONS; ++button, pressed <<= 2) {
            actor_event_t event;
            if (!(mask & (pressed | pressed << 1))) continue;
            event.type = mask & pressed ? ACTOR_EVENT_PRESS : ACTOR_EVENT_RELEASE;
            event.button = button;                              // numbered as the driver's
            event.pos = cursor->bounds.point;
            actor_send_event(root, &event);
        }
    }
}
