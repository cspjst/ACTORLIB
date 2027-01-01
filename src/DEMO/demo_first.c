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
    actor_cursor_set_t* cursors;
    actor_t* stage;
    actor_cursor_simple_t* cursor;
    actor_orbit_t orbit;
    gfx_mode_t old_mode;
    char under[GFX_BLOCK_BYTES(CELL_WIDTH, CELL_HEIGHT)];
    gfx_point_t at;
    uint16_t tick = 0;

    // 1. the art
    cursors = actor_cursor_set_load_pbm("..\\img\\CURSORS.PBM", "..\\img\\CURSORS.POS", CELL_HEIGHT);
    if (!cursors) return;

    // 2. the actors
    stage = actor_new(NULL);
    if (!stage) { actor_cursor_set_free(cursors); return; }
    cursor = actor_cursor_simple_new((actor_composite_t*)stage, cursors, 0);
    if (!cursor) { actor_free(stage); actor_cursor_set_free(cursors); return; }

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
    actor_cursor_set_free(cursors);
}
