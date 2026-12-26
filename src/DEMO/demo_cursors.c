/**
 * The cursor strip, block pasted for review, then masked and moving round a circle over white. Written by Claude.
 */
#include <conio.h>
#include <stdio.h>
#include <stdint.h>

#include "demo_cursors.h"
#include "demo_sin.h"
#include "../GFX/gfx.h"

#define DEMO_CURSOR_ART     "..\\img\\CURSORS.PBM"
#define DEMO_CELL_HEIGHT    8       // 16 x 8 cells: image in the even cells, its mask in the next
#define DEMO_PAIRS          5
#define DEMO_GAP_X          32      // pixels between pairs, a multiple of 8 for the byte-aligned paste
#define DEMO_GAP_Y          4       // rows between an image and its mask
#define DEMO_WHITE          0xFFFF, 0xFFFF      // every pixel on, even rows then odd
#define DEMO_RY             60      // circle radius in rows; rx makes it round on a 4:3 monitor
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

// the 5 cursors evenly spaced round a circle, turning clockwise one step a frame; ENTER stops them, ENTER again leaves
// each frame, once gfx_sync_area says the circle's rows are safe: restore every save-under in reverse order,
// then save and draw each
// a 16 x 8 blit at x touches only the 2 bytes from x / 8 (the preshifts wrap within the cell), so a 16 x 8
// block copy at the same x saves exactly what it covers
static void orbit(const gfx_strip_t* strip, uint16_t cutoff) {
    gfx_slice_t* images[DEMO_PAIRS];
    gfx_slice_t* masks[DEMO_PAIRS];
    char saves[DEMO_PAIRS][DEMO_SAVE_BYTES];
    uint32_t at[DEMO_PAIRS];
    int16_t rx, x, y;
    uint16_t cw, ch, top, bottom;
    uint8_t a;
    uint8_t turn = 0;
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
        rx = (int16_t)((int32_t)DEMO_RY * GFX_SCREEN_WIDTH * 3 / (GFX_SCREEN_HEIGHT * 4L));
        top = GFX_SCREEN_HEIGHT / 2 - DEMO_RY - ch / 2 - 1;        // every row a cursor can cover, old or new
        bottom = GFX_SCREEN_HEIGHT / 2 + DEMO_RY + ch / 2 + 1;
        gfx_fill_rows(DEMO_WHITE);
        for (;;) {
            gfx_sync_area(top, bottom, cutoff);
            if (drawn) {                                    // nothing to restore before the first frame
                for (uint16_t i = DEMO_PAIRS; i-- > 0; )
                    gfx_block_paste(saves[i], at[i], cw, ch);
            }
            for (uint16_t i = 0; i < DEMO_PAIRS; ++i) {
                a = (uint8_t)(turn + (i * 256u) / DEMO_PAIRS);
                x = GFX_SCREEN_WIDTH / 2  + (int16_t)(((int32_t)rx * DEMO_SIN[(uint8_t)(a + 64)]) >> 8) - cw / 2;
                y = GFX_SCREEN_HEIGHT / 2 + (int16_t)(((int32_t)DEMO_RY * DEMO_SIN[a]) >> 8) - ch / 2;
                at[i] = GFX_POINT(x, y);
                gfx_block_copy(saves[i], at[i], cw, ch);
                gfx_blit_draw(images[i]->blocks, masks[i]->blocks, at[i], cw, ch);
            }
            drawn = 1;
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

    printf("preparing assets, wait...\n");
    bmp = gfx_bmp_load_pbm(DEMO_CURSOR_ART, 1);
    if (!bmp) { printf("can't load %s\n", DEMO_CURSOR_ART); return; }
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return; }   // inverted: images white, masks black
    strip = gfx_strip_new(bmp, DEMO_CELL_HEIGHT);
    if (!strip) { gfx_bmp_free(bmp); return; }
    printf("cursors: %u images over their masks, press <ENTER>;\n", DEMO_PAIRS);
    printf("then <ENTER> for them circling over white, <ENTER> to stop them, and <ENTER> again to leave\n");
    getchar();
    old = gfx_enter();
    cutoff = gfx_sync_can_race() ? DEMO_SYNC_RACE : GFX_SYNC_CHASE; // once, after the mode change: race or chase
    draw_pairs(strip);
    getchar();
    orbit(strip, cutoff);
    gfx_leave(old);
    gfx_strip_free(strip);              // frees bmp too
}
