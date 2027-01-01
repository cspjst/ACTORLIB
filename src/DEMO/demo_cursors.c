/**
 * The cursor strip, block pasted for review, then the 5 cursors as actor_cursor_simple_t actors, children of a ring actor
 * whose move handler is an orbit, the ring a child of the stage, whose own move handler sways it left and right,
 * over white. Written by Claude.
 */
#include <conio.h>
#include <stdio.h>
#include <stdint.h>

#include "demo_cursors.h"
#include "../GFX/gfx.h"
#include "../include/BIOS/bios_clock_services.h"
#include "../ACTOR/actor.h"
#include "../ACTOR/actor_cursor_simple.h"
#include "../ACTOR/actor_orbit.h"
#include "../include/FXP/fxp_constants.h"
#include "../include/FXP/fxp_operators.h"
#include "../include/FXP/fxp_parts.h"
#include "../include/FXP/fxp_trigonometry.h"

#define DEMO_CURSOR_ART     "..\\img\\CURSORS.PBM"
#define DEMO_HOTSPOTS       "..\\img\\CURSORS.POS"   // dx dy of each cursor's select point, one pair a line
#define DEMO_CELL_HEIGHT    8       // 16 x 8 cells: image in the even cells, its mask in the next
#define DEMO_PAIRS          5
#define DEMO_GAP_X          32      // pixels between pairs, a multiple of 8 for the byte-aligned paste
#define DEMO_GAP_Y          4       // rows between an image and its mask
#define DEMO_WHITE          0xFFFF, 0xFFFF      // every pixel on, even rows then odd
#define DEMO_R              60      // circle radius, in pixels both ways: no aspect correction
#define DEMO_SWAY           200     // pixels the stage swings either side of the centre
#define DEMO_BENCH_TURNS    64      // the benchmark updates the stage 256 times, 5 cursors each, this many times
#define DEMO_SAVE_BYTES     16      // a save-under: 2 bytes x 8 rows, all a 16 x 8 blit touches
// race cutoff for this update, by cga_sync_area's rule (race is safe while top >= update lines - 38):
// 5 x (paste, copy, blit) of 16 x 8 is about 3.3 ms, 52 lines, scaled from the card's 6.3 ms (estimated,
// not measured on an XT); allowing up to 70 lines gives 32, and the circle's top row is 35, so it races
#define DEMO_SYNC_RACE      32

static void draw_pairs(const gfx_strip_t* strip) {
    gfx_slice_t* image;
    gfx_slice_t* mask;
    uint16_t cw, ch, x0, y0, x;

    image = gfx_strip_slice(strip, 0);                      // the cell size, to centre the row
    if (!image) return;
    cw = image->width;
    ch = image->height;
    gfx_slice_free(image);
    x0 = ((GFX_SCREEN_WIDTH - (DEMO_PAIRS * cw + (DEMO_PAIRS - 1) * DEMO_GAP_X)) / 2) & ~7u;   // on a byte
    y0 = (GFX_SCREEN_HEIGHT - (2 * ch + DEMO_GAP_Y)) / 2;
    for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
        image = gfx_strip_slice(strip, 2 * i);
        mask = gfx_strip_slice(strip, 2 * i + 1);
        if (image && mask) {
            x = x0 + i * (cw + DEMO_GAP_X);
            gfx_block_paste(image->blocks[0], GFX_POINT(x, y0), cw, ch);
            gfx_block_paste(mask->blocks[0], GFX_POINT(x, y0 + ch + DEMO_GAP_Y), cw, ch);
        }
        gfx_slice_free(image);
        gfx_slice_free(mask);
    }
}

// each cursor's hotspot from CURSORS.POS; 0, 0 for any the file doesn't give
static void load_hotspots(gfx_point_t* hotspots) {
    FILE* f = fopen(DEMO_HOTSPOTS, "r");
    int dx, dy;
    for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
        hotspots[i].x = hotspots[i].y = 0;
        if (f && fscanf(f, "%d %d", &dx, &dy) == 2) {
            hotspots[i].x = (uint16_t)dx;
            hotspots[i].y = (uint16_t)dy;
        }
    }
    if (f) fclose(f);
    else printf("can't open %s: hotspots 0, 0\n", DEMO_HOTSPOTS);
}

// a move handler of the demo's own: sways the actor it is set on left and right of centre x, sinusoidally,
// so its children, and theirs, go with it
typedef struct {
    actor_mover_t base;
    int16_t     centre;         // x the actor swings about
    uint16_t    amplitude;      // pixels either side
    fxp_bam8_t  step;           // BAM8 a frame
} sway_t;

static void sway_move(const actor_mover_t* mover, actor_t* actor, uint16_t tick) {
    const sway_t* sway = (const sway_t*)mover;
    fxp_bam8_t a = (fxp_bam8_t)(sway->step * tick);
    actor_move_to(actor, sway->centre + fxp_part_whole(fxp_mul(FXP_FIX_INT(sway->amplitude), fxp_sin(a))),
                  (int16_t)actor->pos.y);
}

// the cost of moving alone: DEMO_BENCH_TURNS full turns of the stage's orbit, 5 cursors placed each update, timed on
// the BIOS clock (18.2 ticks a second; a run across midnight reads wrong); the sum keeps the compiler from dropping it
static void bench(actor_t* stage, actor_cursor_simple_t** cursors) {
    bios_ticks_since_midnight_t t0, t1;
    uint32_t sum = 0;
    uint32_t n = (uint32_t)DEMO_BENCH_TURNS * 256 * DEMO_PAIRS;
    bios_read_system_clock(&t0);
    for (uint16_t k = 0; k < DEMO_BENCH_TURNS; ++k)
        for (uint16_t t = 0; t < 256; ++t) {
            actor_update(stage, t);
            sum += actor_cursor_simple_corner(cursors[t % DEMO_PAIRS]).u;
        }
    bios_read_system_clock(&t1);
    uint32_t tenths = (t1 - t0) * 549250UL / n;     // a tick is 54,925 us: tenths of a us per position
    printf("fxp: %lu positions in %lu ticks, %lu.%lu us each (check %lx)\n",
           n, t1 - t0, tenths / 10, tenths % 10, sum);
}

// the cursors evenly spaced round the stage, turning clockwise one step a frame; ENTER stops them, ENTER again leaves
// each frame: update the stage, whose orbit moves its children, then once gfx_sync_area says the circle's rows are
// safe, restore every save-under, save under every cursor's new corner, and paint the stage, which paints the cursors
// the saves are all taken before any paint, so each holds clean background and the restores can go in any order
static void orbit(actor_t* stage, actor_cursor_simple_t** cursors, uint16_t cutoff, uint32_t* frames) {
    char saves[DEMO_PAIRS][DEMO_SAVE_BYTES];
    gfx_point_t at[DEMO_PAIRS];
    uint16_t cw = cursors[0]->cursor->width;
    uint16_t ch = cursors[0]->cursor->height;
    uint16_t top = GFX_SCREEN_HEIGHT / 2 - DEMO_R - ch - 1;     // every row a cursor can cover, old or new,
    uint16_t bottom = GFX_SCREEN_HEIGHT / 2 + DEMO_R + ch + 1;  // whatever its hotspot
    uint16_t tick = 0;
    int drawn = 0;

    gfx_fill_rows(DEMO_WHITE);
    for (;;) {
        actor_update(stage, tick);
        gfx_sync_area(top, bottom, cutoff);
        if (drawn) {                                        // nothing to restore before the first frame
            for (uint16_t i = 0; i < DEMO_PAIRS; ++i) gfx_block_paste(saves[i], at[i].u, cw, ch);
        }
        for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
            at[i] = actor_cursor_simple_corner(cursors[i]);
            gfx_block_copy(saves[i], at[i].u, cw, ch);
        }
        actor_paint(stage);
        drawn = 1;
        ++*frames;
        ++tick;
        if (kbhit() && getch() == '\r') {                   // ENTER stops them where they are
            while (getch() != '\r') {}                      // and ENTER again leaves
            break;
        }
    }
}

void demo_cursors() {
    gfx_mode_t old;
    gfx_strip_t* strip;
    gfx_bmp_t* bmp;
    actor_t* stage;
    actor_cursor_simple_t* cursors[DEMO_PAIRS];
    actor_t* ring;
    actor_orbit_t orbit_mover;
    sway_t sway_mover = { { sway_move }, GFX_SCREEN_WIDTH / 2, DEMO_SWAY, 1 };
    gfx_point_t hotspots[DEMO_PAIRS];
    uint16_t cutoff;
    uint32_t frames = 0;
    bios_ticks_since_midnight_t t0, t1;

    printf("preparing assets, wait...\n");
    printf("  loading %s\n", DEMO_CURSOR_ART);
    bmp = gfx_bmp_load_pbm(DEMO_CURSOR_ART, 1);
    if (!bmp) { printf("can't load %s\n", DEMO_CURSOR_ART); return; }
    printf("  optimising: inverting, and making the 7 shifted copies\n");
    if (!gfx_bmp_optimise(bmp)) { printf("can't optimise it\n"); gfx_bmp_free(bmp); return; }   // images white, masks black
    printf("  cutting it into %u x %u cells\n", bmp->width, DEMO_CELL_HEIGHT);
    strip = gfx_strip_new(bmp, DEMO_CELL_HEIGHT);
    if (!strip) { printf("can't cut it\n"); gfx_bmp_free(bmp); return; }
    printf("  reading the hotspots from %s\n", DEMO_HOTSPOTS);
    load_hotspots(hotspots);
    printf("  casting: a stage that sways, a ring that orbits, and %u cursors\n", DEMO_PAIRS);
    stage = actor_new(NULL);                                // a plain actor: it paints only its children
    if (!stage) { gfx_strip_free(strip); return; }
    ring = actor_new((actor_composite_t*)stage);            // the cursors turn round it
    if (!ring) { actor_free(stage); gfx_strip_free(strip); return; }
    actor_move_to(stage, GFX_SCREEN_WIDTH / 2, GFX_SCREEN_HEIGHT / 2);    // the ring with it: the orbit's centre
    actor_orbit_init(&orbit_mover, DEMO_R, 2);              // a turn in 128 frames
    actor_set_mover(ring, &orbit_mover.base);
    actor_set_mover(stage, &sway_mover.base);               // a swing either way in 256 frames
    for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
        cursors[i] = actor_cursor_simple_new((actor_composite_t*)ring, strip, i, hotspots[i]);
        if (!cursors[i]) { actor_free(stage); gfx_strip_free(strip); return; }
    }
    printf("  timing %lu cursor moves, a while on an XT...\n", (uint32_t)DEMO_BENCH_TURNS * 256 * DEMO_PAIRS);
    bench(stage, cursors);
    printf("cursors: %u images over their masks, press <ENTER>;\n", DEMO_PAIRS);
    printf("then <ENTER> for them circling over white, <ENTER> to stop them, and <ENTER> again to leave\n");
    getchar();
    old = gfx_enter();
    cutoff = gfx_sync_can_race() ? DEMO_SYNC_RACE : GFX_SYNC_CHASE; // once, after the mode change: race or chase
    draw_pairs(strip);
    getchar();
    bios_read_system_clock(&t0);
    orbit(stage, cursors, cutoff, &frames);         // the time includes the pause after the first ENTER
    bios_read_system_clock(&t1);
    gfx_leave(old);
    if (t1 > t0) printf("orbit: %lu frames in %lu ticks, %lu frames a second\n", frames, t1 - t0, frames * 182UL / ((t1 - t0) * 10UL));
    actor_free(stage);                              // the cursors and their slices too
    gfx_strip_free(strip);                          // frees bmp too
}
