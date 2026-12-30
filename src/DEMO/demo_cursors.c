/**
 * The cursor strip, block pasted for review, then masked and moving round a circle over white, every
 * position worked out live with FXPLIB. Written by Claude.
 */
#include <conio.h>
#include <stdio.h>
#include <stdint.h>

#include "demo_cursors.h"
#include "../GFX/gfx.h"
#include "../include/FXP/fxp_constants.h"
#include "../include/FXP/fxp_operators.h"
#include "../include/FXP/fxp_parts.h"
#include "../include/FXP/fxp_trigonometry.h"
#include "../include/BIOS/bios_clock_services.h"

#define DEMO_CURSOR_ART     "..\\img\\CURSORS.PBM"
#define DEMO_CELL_HEIGHT    8       // 16 x 8 cells: image in the even cells, its mask in the next
#define DEMO_PAIRS          5
#define DEMO_GAP_X          32      // pixels between pairs, a multiple of 8 for the byte-aligned paste
#define DEMO_GAP_Y          4       // rows between an image and its mask
#define DEMO_WHITE          0xFFFF, 0xFFFF      // every pixel on, even rows then odd
#define DEMO_R              60      // circle radius, in pixels both ways: no aspect correction
#define DEMO_BENCH_TURNS    64      // the benchmark works out 5 x 256 positions this many times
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

// one cursor's top left at BAM8 angle a, live: fxp_cos and fxp_sin, each scaled by fxp_mul, whole pixels
static uint32_t at_angle(fxp_bam8_t a, uint16_t cw, uint16_t ch) {
    int16_t x = GFX_SCREEN_WIDTH / 2  + fxp_part_whole(fxp_mul(FXP_FIX_INT(DEMO_R), fxp_cos(a))) - cw / 2;
    int16_t y = GFX_SCREEN_HEIGHT / 2 + fxp_part_whole(fxp_mul(FXP_FIX_INT(DEMO_R), fxp_sin(a))) - ch / 2;
    return GFX_POINT(x, y);
}

// the cost of the maths alone: DEMO_BENCH_TURNS full turns of the 5 cursors' positions, timed on the BIOS clock
// (18.2 ticks a second; a run across midnight reads wrong); the sum keeps the compiler from dropping the work
static void bench(uint16_t cw, uint16_t ch) {
    bios_ticks_since_midnight_t t0, t1;
    uint32_t sum = 0;
    uint32_t n = (uint32_t)DEMO_BENCH_TURNS * 256 * DEMO_PAIRS;
    bios_read_system_clock(&t0);
    for (uint16_t k = 0; k < DEMO_BENCH_TURNS; ++k)
        for (uint16_t t = 0; t < 256; ++t)
            for (uint16_t i = 0; i < DEMO_PAIRS; ++i)
                sum += at_angle((fxp_bam8_t)(t + (i * 256u) / DEMO_PAIRS), cw, ch);
    bios_read_system_clock(&t1);
    uint32_t tenths = (t1 - t0) * 549250UL / n;     // a tick is 54,925 us: tenths of a us per position
    printf("fxp: %lu positions in %lu ticks, %lu.%lu us each (check %lx)\n",
           n, t1 - t0, tenths / 10, tenths % 10, sum);
}

// the 5 cursors evenly spaced round a circle, turning clockwise one step a frame; ENTER stops them, ENTER again leaves
// each frame, once gfx_sync_area says the circle's rows are safe: restore every save-under in reverse order,
// then save and draw each
// a 16 x 8 blit at x touches only the 2 bytes from x / 8 (the preshifts wrap within the cell), so a 16 x 8
// block copy at the same x saves exactly what it covers
static void orbit(const gfx_strip_t* strip, uint16_t cutoff, uint32_t* frames) {
    gfx_slice_t* images[DEMO_PAIRS];
    gfx_slice_t* masks[DEMO_PAIRS];
    char saves[DEMO_PAIRS][DEMO_SAVE_BYTES];
    uint32_t at[DEMO_PAIRS];
    uint16_t cw, ch, top, bottom;
    fxp_bam8_t turn = 0;
    int drawn = 0;
    int ok = 1;

    for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
        images[i] = gfx_strip_slice(strip, 2 * i);
        masks[i] = gfx_strip_slice(strip, 2 * i + 1);
        if (!images[i] || !masks[i]) ok = 0;
    }
    if (ok) {
        cw = images[0]->width;
        ch = images[0]->height;
        top = GFX_SCREEN_HEIGHT / 2 - DEMO_R - ch / 2 - 1;         // every row a cursor can cover, old or new
        bottom = GFX_SCREEN_HEIGHT / 2 + DEMO_R + ch / 2 + 1;
        gfx_fill_rows(DEMO_WHITE);
        for (;;) {
            gfx_sync_area(top, bottom, cutoff);
            if (drawn) {                                    // nothing to restore before the first frame
                for (uint16_t i = DEMO_PAIRS; i-- > 0; )
                    gfx_block_paste(saves[i], at[i], cw, ch);
            }
            for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
                at[i] = at_angle((fxp_bam8_t)(turn + (i * 256u) / DEMO_PAIRS), cw, ch);
                gfx_block_copy(saves[i], at[i], cw, ch);
                gfx_blit_draw(images[i]->blocks, masks[i]->blocks, at[i], cw, ch);
            }
            drawn = 1;
            ++*frames;
            ++turn;                                         // wraps at 256, a full turn
            if (kbhit() && getch() == '\r') {               // ENTER stops them where they are
                while (getch() != '\r') {}                  // and ENTER again leaves
                break;
            }
        }
    }
    for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
        gfx_slice_free(images[i]);
        gfx_slice_free(masks[i]);
    }
}

void demo_cursors() {
    gfx_mode_t old;
    gfx_strip_t* strip;
    gfx_bmp_t* bmp;
    uint16_t cutoff;
    uint32_t frames = 0;
    bios_ticks_since_midnight_t t0, t1;

    printf("preparing assets, wait...\n");
    bmp = gfx_bmp_load_pbm(DEMO_CURSOR_ART, 1);
    if (!bmp) { printf("can't load %s\n", DEMO_CURSOR_ART); return; }
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return; }   // inverted: images white, masks black
    strip = gfx_strip_new(bmp, DEMO_CELL_HEIGHT);
    if (!strip) { gfx_bmp_free(bmp); return; }
    bench(16, DEMO_CELL_HEIGHT);
    printf("cursors: %u images over their masks, press <ENTER>;\n", DEMO_PAIRS);
    printf("then <ENTER> for them circling over white, <ENTER> to stop them, and <ENTER> again to leave\n");
    getchar();
    old = gfx_enter();
    cutoff = gfx_sync_can_race() ? DEMO_SYNC_RACE : GFX_SYNC_CHASE; // once, after the mode change: race or chase
    draw_pairs(strip);
    getchar();
    bios_read_system_clock(&t0);
    orbit(strip, cutoff, &frames);                  // the time includes the pause after the first ENTER
    bios_read_system_clock(&t1);
    gfx_leave(old);
    if (t1 > t0) printf("orbit: %lu frames in %lu ticks, %lu frames a second\n", frames, t1 - t0, frames * 182UL / ((t1 - t0) * 10UL));
    gfx_strip_free(strip);              // frees bmp too
}
