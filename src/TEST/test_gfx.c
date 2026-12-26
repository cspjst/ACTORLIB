/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
/**
 * Test harness for the gfx_ layer. Written by Claude.
 * Uses only gfx_ names, so it should build and pass unchanged on another adapter,
 * given card art for it.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "test_gfx.h"
#include "../GFX/gfx.h"

#define TEST_ART        "..\\img\\CARDPACK.PBM"
#define TEST_LOG        "TESTGFX.TXT"
#define TEST_CELL       40      // cell height
#define TEST_CELLS      60
#define TEST_FACE       0
#define TEST_MASK       53
#define TEST_MAX        32

static const char* names[TEST_MAX];
static int passed[TEST_MAX];
static int count = 0;

// results are kept until the screen is back in text mode
static void check(const char* name, int ok) {
    if (count < TEST_MAX) { names[count] = name; passed[count++] = ok; }
}

static int report(FILE* f) {
    int failed = 0;
    for (int i = 0; i < count; ++i) {
        fprintf(f, "%s  %s\n", passed[i] ? "pass" : "FAIL", names[i]);
        if (!passed[i]) ++failed;
    }
    fprintf(f, "%d checks, %d failed\n", count, failed);
    return failed;
}

// true if the screen holds exactly what is in expect
static int screen_is(const char* expect, char* buf) {
    gfx_screen_copy(buf);
    return memcmp(expect, buf, GFX_SCREEN_BYTES) == 0;
}

static void test_macros() {
    gfx_point_t p;
    p.x = 300; p.y = 123;
    check("GFX_POINT matches gfx_point_t", GFX_POINT(300, 123) == p.u);
    p.x = GFX_SCREEN_WIDTH - 1; p.y = GFX_SCREEN_HEIGHT - 1;
    check("GFX_POINT at the last pixel", GFX_POINT(GFX_SCREEN_WIDTH - 1, GFX_SCREEN_HEIGHT - 1) == p.u);
    check("GFX_BLOCK_BYTES of the screen", GFX_BLOCK_BYTES(GFX_SCREEN_WIDTH, GFX_SCREEN_HEIGHT) == GFX_SCREEN_BYTES);
    check("GFX_BLOCK_BYTES rounds up", GFX_BLOCK_BYTES(33, 2) == GFX_BLOCK_BYTES(40, 2)
                                    && GFX_BLOCK_BYTES(41, 2) > GFX_BLOCK_BYTES(40, 2));
}

// draw at every x mod 8, put the background back each time
static void test_draw(const gfx_slice_t* card, const gfx_slice_t* mask, char* under, const char* back, char* buf) {
    int drawn = 1, restored = 1;
    for (uint16_t i = 0; i < 8; ++i) {
        uint32_t p = GFX_POINT(200 + i, 61 + i);        // odd and even rows
        gfx_block_copy(under, p, card->width, card->height);
        gfx_blit_draw((const char**)card->blocks, (const char**)mask->blocks, p, card->width, card->height);
        if (screen_is(back, buf)) drawn = 0;
        gfx_block_paste(under, p, card->width, card->height);
        if (!screen_is(back, buf)) restored = 0;
    }
    check("gfx_blit_draw draws at all 8 shifts", drawn);
    check("gfx_block_copy, _paste restore the screen", restored);
}

// the drag frame: sync, move the save-under, draw; x 2, y 1 per frame
static void test_drag(const gfx_slice_t* card, const gfx_slice_t* mask, char* under, const char* back, char* buf, uint16_t cutoff) {
    uint16_t x = 0, y = 0, w = card->width, h = card->height;
    uint32_t p = GFX_POINT(x, y), p_new;
    gfx_block_copy(under, p, w, h);
    gfx_blit_draw((const char**)card->blocks, (const char**)mask->blocks, p, w, h);
    while (x + 2 + w <= GFX_SCREEN_WIDTH && y + 1 + h <= GFX_SCREEN_HEIGHT) {
        x += 2; ++y;
        p_new = GFX_POINT(x, y);
        gfx_sync_area(y - 1, y + h, cutoff);
        gfx_block_paste_copy(under, p, p_new, w, h);
        gfx_blit_draw((const char**)card->blocks, (const char**)mask->blocks, p_new, w, h);
        p = p_new;
    }
    gfx_block_paste(under, p, w, h);
    check("a drag leaves the screen as it was", screen_is(back, buf));
}

int test_gfx() {
    gfx_bmp_t* bmp = NULL;
    gfx_strip_t* strip = NULL;
    gfx_slice_t* card = NULL;
    gfx_slice_t* mask = NULL;
    char* back = malloc(GFX_SCREEN_BYTES);
    char* buf = malloc(GFX_SCREEN_BYTES);
    char* under = NULL;
    gfx_mode_t old, was;
    int race = -1, failed;
    FILE* f;

    test_macros();
    bmp = gfx_bmp_load_pbm(TEST_ART, 1);
    if (bmp && !gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); bmp = NULL; }
    if (bmp) strip = gfx_strip_new(bmp, TEST_CELL);
    if (bmp && !strip) gfx_bmp_free(bmp);
    if (strip) {
        card = gfx_strip_slice(strip, TEST_FACE);
        mask = gfx_strip_slice(strip, TEST_MASK);
    }
    check("load the art, cut it into cells", strip && strip->cell_count == TEST_CELLS && card && mask);
    if (card) {
        check("GFX_BLOCK_BYTES of a card is its block size", GFX_BLOCK_BYTES(card->width, card->height) == card->block_size);
        under = malloc(GFX_BLOCK_BYTES(card->width, card->height));
    }
    check("memory", back && buf && under);

    if (back && buf && under && card && mask) {
        for (uint16_t i = 0; i < GFX_SCREEN_BYTES; ++i) back[i] = (char)(i * 7 + (i >> 8));      // no two rows alike
        old = gfx_enter();
        race = gfx_sync_can_race();
        gfx_screen_paste(back);
        check("gfx_screen_paste, _copy round trip", screen_is(back, buf));
        test_draw(card, mask, under, back, buf);
        // the drag, over a 50% grey
        for (uint16_t i = 0; i < GFX_SCREEN_BYTES; ++i)
            back[i] = (char)((i / (GFX_SCREEN_BYTES / GFX_SCREEN_HEIGHT)) & 1 ? 0x55 : 0xAA);
        gfx_sync();
        gfx_fill_rows(0xAAAA, 0x5555);
        check("gfx_fill_rows fills even and odd rows", screen_is(back, buf));
        test_drag(card, mask, under, back, buf, race ? GFX_SYNC_RACE : GFX_SYNC_CHASE);
        gfx_cls();
        memset(back, 0, GFX_SCREEN_BYTES);
        check("gfx_cls clears the screen", screen_is(back, buf));
        was = gfx_leave(old);
        check("gfx_enter changed the mode", was != old);
        was = gfx_leave(old);
        check("gfx_leave put the old mode back", was == old);
    }

    printf("gfx_ layer, %u x %u, sync: %s\n", GFX_SCREEN_WIDTH, GFX_SCREEN_HEIGHT,
           race < 0 ? "not run" : race ? "race or chase" : "chase only");
    failed = report(stdout);
    f = fopen(TEST_LOG, "w");
    if (f) { report(f); fclose(f); }

    free(under); free(buf); free(back);
    if (mask) gfx_slice_free(mask);
    if (card) gfx_slice_free(card);
    if (strip) gfx_strip_free(strip);        // frees bmp too
    return failed;
}
