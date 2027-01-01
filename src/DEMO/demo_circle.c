/**
 * The card circle from CGALIB's test_hi_blit_circle, on the gfx_ layer, placed with FXPLIB. Written by Claude.
 */
#include <stdio.h>
#include <stdint.h>

#include "demo_circle.h"
#include "../GFX/gfx.h"
#include "../include/FXP/fxp_constants.h"
#include "../include/FXP/fxp_operators.h"
#include "../include/FXP/fxp_parts.h"
#include "../include/FXP/fxp_trigonometry.h"
#include "../include/BIOS/bios_clock_services.h"

#define DEMO_ART            "..\\img\\CARDPACK.PBM"
#define DEMO_CARD_HEIGHT    40
#define DEMO_FACES          52      // cells 0..51 are the faces
#define DEMO_MASK_CELL      53
#define DEMO_BACK_FIRST     54      // cells 54..59 are the backs
#define DEMO_BACKS          6
#define DEMO_CARDS          (DEMO_FACES + DEMO_BACKS)
#define DEMO_GREY           0xAAAA, 0x5555      // 50% dither, even rows then odd

// clockwise from 3 o'clock, drawn in reverse: the last card first, each card under the next
// each position is worked out live with fxp_cos, fxp_sin and fxp_mul: no table, no aspect correction
// (one radius, the tallest that keeps every card on screen, so it is a tall ellipse on a 4:3 monitor)
static void draw_circle(const gfx_strip_t* strip, gfx_slice_t* mask) {
    fxp16_t r = FXP_FIX_INT((GFX_SCREEN_HEIGHT - mask->height) / 2);           // 80 on CGA
    for (uint16_t i = DEMO_CARDS; i-- > 0; ) {
        uint16_t n = (i < DEMO_FACES) ? i : i - DEMO_FACES + DEMO_BACK_FIRST;   // skip cells 52 and 53
        fxp_bam8_t a = (fxp_bam8_t)((i * 256u) / DEMO_CARDS);                   // BAM8: 256 to a full turn
        gfx_slice_t* card = gfx_strip_slice(strip, n);
        if (!card) return;
        int16_t x = GFX_SCREEN_WIDTH / 2  + fxp_part_whole(fxp_mul(r, fxp_cos(a)));
        int16_t y = GFX_SCREEN_HEIGHT / 2 + fxp_part_whole(fxp_mul(r, fxp_sin(a)));
        gfx_blit_draw(
            card->blocks,
            mask->blocks,
            GFX_POINT(x - card->width / 2, y - card->height / 2),   // centred on x, y
            card->width,
            card->height
        );
        gfx_slice_free(card);
    }
}

void demo_circle() {
    gfx_mode_t old;
    gfx_slice_t* mask;
    gfx_strip_t* strip;
    gfx_bmp_t* bmp;
    bios_ticks_since_midnight_t t0, t1;

    printf("preparing assets, wait...\n");
    bmp = gfx_bmp_load_pbm(DEMO_ART, 1);            // block 0 only: gfx_bmp_optimise makes the other 7
    if (!bmp) { printf("can't load %s\n", DEMO_ART); return; }
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return; }   // invert, then the 7 shifted copies
    strip = gfx_strip_new(bmp, DEMO_CARD_HEIGHT);
    if (!strip) { gfx_bmp_free(bmp); return; }
    mask = gfx_strip_slice(strip, DEMO_MASK_CELL);
    if (mask) {
        printf("card circle: %u faces and backs over grey, press <ENTER>, and again to leave\n", DEMO_CARDS);
        getchar();
        old = gfx_enter();
        gfx_sync();
        gfx_fill_rows(DEMO_GREY);
        bios_read_system_clock(&t0);
        draw_circle(strip, mask);
        bios_read_system_clock(&t1);
        getchar();
        gfx_leave(old);
        printf("%u cards placed and drawn in %lu ticks (%lu ms)\n", DEMO_CARDS, t1 - t0, (t1 - t0) * 55UL);
        gfx_slice_free(mask);
    }
    gfx_strip_free(strip);              // frees bmp too
}
