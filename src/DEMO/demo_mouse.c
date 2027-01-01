/**
 * The hand cursor following the mouse. Written by Claude.
 */
#include <conio.h>
#include <stdio.h>
#include <stdint.h>

#include "demo_mouse.h"
#include "../GFX/gfx.h"
#include "../ACTOR/actor.h"
#include "../ACTOR/actor_cursor_simple.h"
#include "../ACTOR/actor_mover_mouse.h"
#include "../include/BIOS/bios_clock_services.h"
#include "../include/MOUSE/mouse_services.h"

#define CELL_WIDTH  16
#define CELL_HEIGHT 8
#define HAND        0                   // the hand's pair in the strip
#define HAND_X      3                   // its hotspot, the fingertip, as in CURSORS.POS
#define HAND_Y      1
#define RACE        0                   // one small cursor is done before the beam leaves the retrace: always race it

// wait until the rows of a cell at a and at b can be changed without the beam catching it
static void sync(gfx_point_t a, gfx_point_t b, uint16_t cutoff) {
    int16_t ya = (int16_t)a.y;
    int16_t yb = (int16_t)b.y;
    int16_t top = ya < yb ? ya : yb;
    int16_t bottom = (ya < yb ? yb : ya) + CELL_HEIGHT;
    if (top < 0) top = 0;
    if (bottom > (int16_t)GFX_SCREEN_HEIGHT) bottom = GFX_SCREEN_HEIGHT;
    gfx_sync_area(top, bottom, cutoff);
}

void demo_mouse() {
    char under[GFX_BLOCK_BYTES(CELL_WIDTH, CELL_HEIGHT)];
    actor_mover_mouse_t mouse;
    gfx_point_t hotspot;
    gfx_bmp_t* bmp;
    gfx_strip_t* strip;
    actor_t* stage;
    actor_cursor_simple_t* cursor;
    gfx_mode_t old_mode;
    bios_ticks_since_midnight_t t0, t1;
    uint16_t buttons, cutoff;
    uint16_t tick = 0;
    gfx_point_t at, next;
    uint32_t frames = 0;

    if (!mouse_reset_get_installed_flag(&buttons)) { printf("no mouse driver: load one, e.g. MOUSE.COM\n"); return; }
    bmp = gfx_bmp_load_pbm("..\\img\\CURSORS.PBM", 1);
    if (!bmp) return;
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return; }
    strip = gfx_strip_new(bmp, CELL_HEIGHT);
    if (!strip) { gfx_bmp_free(bmp); return; }
    stage = actor_new(NULL);
    if (!stage) { gfx_strip_free(strip); return; }
    hotspot.x = HAND_X;
    hotspot.y = HAND_Y;
    cursor = actor_cursor_simple_new((actor_composite_t*)stage, strip, HAND, hotspot);
    if (!cursor) { actor_free(stage); gfx_strip_free(strip); return; }
    actor_mover_mouse_init(&mouse, NULL);           // the driver keeps to the screen: no constrainer needed
    actor_set_mover(&cursor->base, &mouse.base);

    printf("the hand follows the mouse: press a key to start, and another to leave\n");
    getch();
    old_mode = gfx_enter();
    mouse_reset_get_installed_flag(&buttons);       // again, so the driver knows the mode: x 0..639, y 0..199
    cutoff = gfx_sync_can_race() ? RACE : GFX_SYNC_CHASE;
    gfx_fill_rows(0x5555, 0xAAAA);
    actor_update(stage, tick);
    at = actor_cursor_simple_corner(cursor);
    gfx_block_copy_bound(under, at.u, CELL_WIDTH, CELL_HEIGHT, gfx_bound_hang);
    bios_read_system_clock(&t0);
    while (!kbhit()) {
        actor_update(stage, ++tick);
        next = actor_cursor_simple_corner(cursor);
        sync(at, next, cutoff);
        gfx_block_paste_bound(under, at.u, CELL_WIDTH, CELL_HEIGHT, gfx_bound_hang);
        gfx_block_copy_bound(under, next.u, CELL_WIDTH, CELL_HEIGHT, gfx_bound_hang);
        actor_paint(stage);
        at = next;
        ++frames;
    }
    getch();
    bios_read_system_clock(&t1);
    gfx_leave(old_mode);
    if (t1 > t0) printf("%lu frames, %lu a second\n", frames, frames * 182UL / ((t1 - t0) * 10UL));
    actor_free(stage);
    gfx_strip_free(strip);
}
