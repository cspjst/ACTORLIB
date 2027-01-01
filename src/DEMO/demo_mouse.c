/**
 * The hand cursor following the mouse, or the arrow keys. Written by Claude.
 */
#include <stdio.h>
#include <stdint.h>

#include "demo_mouse.h"
#include "../GFX/gfx.h"
#include "../ACTOR/actor.h"
#include "../ACTOR/actor_cursor_simple.h"
#include "../ACTOR/actor_cursor_stateful.h"
#include "../ACTOR/actor_event_key.h"
#include "../ACTOR/actor_event_mouse.h"
#include "../ACTOR/actor_mover_keyboard.h"
#include "../ACTOR/actor_mover_mouse.h"
#include "../include/BIOS/bios_clock_services.h"
#include "../include/BIOS/bios_keyboard_handler.h"
#include "../include/BIOS/bios_keyboard_services.h"
#include "../include/MOUSE/mouse_services.h"

#define CELL_WIDTH  16
#define CELL_HEIGHT 8
#define HAND        0                   // the cursor's looks, by their numbers in the set: no button down
#define FIST        6                   // one down
#define HOURGLASS   7                   // busy
#define PRESSED     1                   // the picture stamped where a button goes down
#define RELEASED    2                   // and where it comes up
#define KEYS_DX     4                   // pixels a frame while an arrow is held
#define KEYS_DY     2                   // half as many, as they are about twice as tall
// higher up than this, let the beam go past before drawing, as it would catch the hand half drawn. On Jeremy's XT with a
// VGA card the hand sank in the top fifth, lines 0 to 40, so it takes about 3.7 ms to redraw; this allows 5
#define CUTOFF_CGA  40                  // a CGA's beam takes 2.4 ms to reach the top line
#define CUTOFF_VGA  60                  // and a VGA's 1.2 ms

// wait until the rows of a cell at a and at b can be changed without the beam catching it
static void sync(gfx_point_t a, gfx_point_t b, uint16_t cutoff, bool is_vga) {
    int16_t ya = (int16_t)a.y;
    int16_t yb = (int16_t)b.y;
    int16_t top = ya < yb ? ya : yb;
    int16_t bottom = (ya < yb ? yb : ya) + CELL_HEIGHT;
    if (top < 0) top = 0;
    if (bottom > (int16_t)GFX_SCREEN_HEIGHT) bottom = GFX_SCREEN_HEIGHT;
    if (is_vga) gfx_sync_area_vga(top, bottom, cutoff);
    else gfx_sync_area(top, bottom, cutoff);
}

// ---- the stage's event handler: a press or a release is stamped on the background ----

typedef struct {
    actor_event_handler_t base;
    actor_cursor_simple_t* stamps[2];   // for a press, and for a release
} stamper_t;

static bool stamp(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    const stamper_t* stamper = (const stamper_t*)handler;
    (void)actor;
    if (event->type > ACTOR_EVENT_RELEASE) return false;
    actor_t* picture = &stamper->stamps[event->type]->base;
    actor_move_to(picture, (int16_t)event->pos.x, (int16_t)event->pos.y);
    picture->visible = true;            // the loop paints it once, and hides it again
    return false;                       // the cursor, below the stage, wants to hear it too
}

// paint the stamps that are wanted, under the cursor: call it while the cursor is off the screen
static void paint_stamps(const stamper_t* stamper) {
    for (int i = 0; i < 2; ++i) {
        actor_t* picture = &stamper->stamps[i]->base;
        actor_paint(picture);
        picture->visible = false;
    }
}

void demo_mouse() {
    char under[GFX_BLOCK_BYTES(CELL_WIDTH, CELL_HEIGHT)];
    actor_mover_mouse_t mouse;
    actor_mover_keyboard_t keyboard;
    actor_constrainer_stop_t screen;
    actor_event_key_t space;
    stamper_t stamper;
    bios_key_t key;
    bios_key_status_t typed;
    uint8_t scan = 0;                               // the last key typed
    actor_cursor_set_t* cursors;
    actor_t* stage;
    actor_cursor_stateful_t* hand;
    actor_cursor_simple_t* cursor;                  // the hand as the simple cursor it is underneath
    gfx_mode_t old_mode;
    bios_ticks_since_midnight_t t0, t1;
    uint16_t buttons, cutoff;
    bool is_vga;
    uint16_t tick = 0;
    gfx_point_t at, next;
    uint32_t frames = 0;

    int has_mouse = mouse_reset_get_installed_flag(&buttons) != 0;
    cursors = actor_cursor_set_load_pbm("..\\img\\CURSORS.PBM", "..\\img\\CURSORS.POS", CELL_HEIGHT);
    if (!cursors) return;
    stage = actor_new(NULL);
    if (!stage) { actor_cursor_set_free(cursors); return; }
    hand = actor_cursor_stateful_new((actor_composite_t*)stage, cursors, HAND, FIST, HOURGLASS);
    if (!hand) { actor_free(stage); actor_cursor_set_free(cursors); return; }
    cursor = &hand->base;
    stamper.base.handle = stamp;
    stamper.stamps[0] = actor_cursor_simple_new(NULL, cursors, PRESSED);
    stamper.stamps[1] = actor_cursor_simple_new(NULL, cursors, RELEASED);
    if (!stamper.stamps[0] || !stamper.stamps[1]) goto done;
    stamper.stamps[0]->base.visible = stamper.stamps[1]->base.visible = false;
    actor_set_event_handler(stage, &stamper.base);
    actor_event_key_init(&space, SCAN_SPACE, ACTOR_BUTTON_LEFT);
    actor_mover_mouse_init(&mouse, NULL);           // the driver keeps to the screen: no constrainer needed
    actor_constrainer_stop_init(&screen, 0, 0, GFX_SCREEN_WIDTH - 1, GFX_SCREEN_HEIGHT - 1);
    actor_mover_keyboard_init(&keyboard, &screen.base, KEYS_DX, KEYS_DY);
    actor_set_mover(&cursor->base, has_mouse ? &mouse.base : &keyboard.base);
    actor_move_to(&cursor->base, GFX_SCREEN_WIDTH / 2, GFX_SCREEN_HEIGHT / 2);

    printf(has_mouse ? "the hand follows the mouse: K for the arrow keys, M for the mouse again, ESC to leave\n"
                     : "no mouse driver, so the arrow keys move the hand: ESC to leave\n");
    printf("click, or press Space, to leave a mark, and another where you let go; B for busy, and again for not\npress a key to start\n");
    bios_wait_for_keystroke_and_read(&key);
    old_mode = gfx_enter();
    if (has_mouse) mouse_reset_get_installed_flag(&buttons);    // again, so the driver knows the mode: x 0..639, y 0..199
    is_vga = gfx_sync_vga_init();
    cutoff = is_vga ? CUTOFF_VGA : gfx_sync_can_race() ? CUTOFF_CGA : GFX_SYNC_CHASE;
    gfx_fill_rows(0x5555, 0xAAAA);
    actor_update(stage, tick);
    at = actor_cursor_simple_corner(cursor);
    gfx_block_copy_bound(under, at.u, CELL_WIDTH, CELL_HEIGHT, gfx_bound_hang);
    if (has_mouse) actor_event_mouse_install();     // after the reset, which would stop it
    bios_keyboard_handler_install();
    bios_read_system_clock(&t0);
    while (scan != SCAN_ESC) {
        scan = 0;
        for (bios_get_keystroke_status(&typed); typed.pressed; bios_get_keystroke_status(&typed)) {
            bios_wait_for_keystroke_and_read(&key);     // it won't wait, as there is one
            scan = key.parts.scan;
        }
        if (scan == SCAN_B) actor_cursor_stateful_set_busy(hand, !hand->busy);
        if (scan == SCAN_K) actor_set_mover(&cursor->base, &keyboard.base);
        if (has_mouse && scan == SCAN_M) {
            // or the hand would jump
            mouse_set_cursor_position(cursor->base.bounds.point.x, cursor->base.bounds.point.y);
            actor_set_mover(&cursor->base, &mouse.base);
        }
        actor_event_mouse_send(stage, &cursor->base);
        actor_event_key_send(&space, stage, &cursor->base);
        actor_update(stage, ++tick);
        next = actor_cursor_simple_corner(cursor);
        sync(at, next, cutoff, is_vga);
        gfx_block_paste_bound(under, at.u, CELL_WIDTH, CELL_HEIGHT, gfx_bound_hang);
        paint_stamps(&stamper);
        gfx_block_copy_bound(under, next.u, CELL_WIDTH, CELL_HEIGHT, gfx_bound_hang);
        actor_paint(stage);
        at = next;
        ++frames;
    }
    bios_read_system_clock(&t1);
    bios_keyboard_handler_remove();
    actor_event_mouse_remove();
    gfx_leave(old_mode);
    if (t1 > t0) printf("%lu frames, %lu a second\n", frames, frames * 182UL / ((t1 - t0) * 10UL));
done:
    actor_cursor_simple_free(stamper.stamps[0]);
    actor_cursor_simple_free(stamper.stamps[1]);
    actor_free(stage);
    actor_cursor_set_free(cursors);
}
