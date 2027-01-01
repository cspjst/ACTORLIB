/**
 * The first program in docs/getting-started.md: keep the two the same. Written by Claude.
 */
#include <conio.h>
#include <stdio.h>
#include <stdint.h>

#include "demo_first.h"
#include "../GFX/gfx.h"
#include "../ACTOR/actor.h"
#include "../ACTOR/actor_cursor_simple.h"
#include "../ACTOR/actor_orbit.h"

#define CELL_WIDTH  16
#define CELL_HEIGHT 8

void demo_first() {
    gfx_bmp_t* bmp;
    gfx_strip_t* strip;
    actor_t* stage;
    actor_cursor_simple_t* cursor;
    actor_orbit_t orbit;
    gfx_point_t hotspot;
    gfx_mode_t old_mode;
    char under[GFX_BLOCK_BYTES(CELL_WIDTH, CELL_HEIGHT)];
    gfx_point_t at;
    uint16_t tick = 0;

    // 1. the art
    bmp = gfx_bmp_load_pbm("..\\img\\CURSORS.PBM", 1);
    if (!bmp) return;
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return; }
    strip = gfx_strip_new(bmp, CELL_HEIGHT);
    if (!strip) { gfx_bmp_free(bmp); return; }

    // 2. the actors
    stage = actor_new(NULL);
    if (!stage) { gfx_strip_free(strip); return; }
    hotspot.x = 3;
    hotspot.y = 1;
    cursor = actor_cursor_simple_new((actor_composite_t*)stage, strip, 0, hotspot);
    if (!cursor) { actor_free(stage); gfx_strip_free(strip); return; }

    // 3. the movement
    actor_move_to(stage, GFX_SCREEN_WIDTH / 2, GFX_SCREEN_HEIGHT / 2);
    actor_orbit_init(&orbit, 60, 2);
    actor_set_mover(stage, &orbit.base);

    // 4. the frame loop
    old_mode = gfx_enter();
    gfx_fill_rows(0xFFFF, 0xFFFF);
    actor_update(stage, tick);
    at = actor_cursor_simple_corner(cursor);
    gfx_block_copy(under, at.u, CELL_WIDTH, CELL_HEIGHT);
    while (!kbhit()) {
        actor_update(stage, tick++);
        gfx_sync();
        gfx_block_paste(under, at.u, CELL_WIDTH, CELL_HEIGHT);
        at = actor_cursor_simple_corner(cursor);
        gfx_block_copy(under, at.u, CELL_WIDTH, CELL_HEIGHT);
        actor_paint(stage);
    }
    getch();
    gfx_leave(old_mode);

    // 5. tidy up
    actor_free(stage);
    gfx_strip_free(strip);
}
