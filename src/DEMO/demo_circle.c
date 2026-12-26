/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
/**
 * The card circle from CGALIB's test_hi_blit_circle, on the gfx_ layer. Written by Claude.
 */
#include <stdio.h>
#include <stdint.h>

#include "demo_circle.h"
#include "../GFX/gfx.h"

#define DEMO_ART            "..\\img\\CARDPACK.PBM"
#define DEMO_CARD_HEIGHT    40
#define DEMO_FACES          52      // cells 0..51 are the faces
#define DEMO_MASK_CELL      53
#define DEMO_BACK_FIRST     54      // cells 54..59 are the backs
#define DEMO_BACKS          6
#define DEMO_CARDS          (DEMO_FACES + DEMO_BACKS)
#define DEMO_GREY           0xAAAA, 0x5555      // 50% dither, even rows then odd

// sin(2 pi i / 256) x 256, cos(a) = DEMO_SIN[(a + 64) & 255], no floating point on the 8086
static const int16_t DEMO_SIN[256] = {
       0,    6,   13,   19,   25,   31,   38,   44,   50,   56,   62,   68,   74,   80,   86,   92,
      98,  104,  109,  115,  121,  126,  132,  137,  142,  147,  152,  157,  162,  167,  172,  177,
     181,  185,  190,  194,  198,  202,  206,  209,  213,  216,  220,  223,  226,  229,  231,  234,
     237,  239,  241,  243,  245,  247,  248,  250,  251,  252,  253,  254,  255,  255,  256,  256,
     256,  256,  256,  255,  255,  254,  253,  252,  251,  250,  248,  247,  245,  243,  241,  239,
     237,  234,  231,  229,  226,  223,  220,  216,  213,  209,  206,  202,  198,  194,  190,  185,
     181,  177,  172,  167,  162,  157,  152,  147,  142,  137,  132,  126,  121,  115,  109,  104,
      98,   92,   86,   80,   74,   68,   62,   56,   50,   44,   38,   31,   25,   19,   13,    6,
       0,   -6,  -13,  -19,  -25,  -31,  -38,  -44,  -50,  -56,  -62,  -68,  -74,  -80,  -86,  -92,
     -98, -104, -109, -115, -121, -126, -132, -137, -142, -147, -152, -157, -162, -167, -172, -177,
    -181, -185, -190, -194, -198, -202, -206, -209, -213, -216, -220, -223, -226, -229, -231, -234,
    -237, -239, -241, -243, -245, -247, -248, -250, -251, -252, -253, -254, -255, -255, -256, -256,
    -256, -256, -256, -255, -255, -254, -253, -252, -251, -250, -248, -247, -245, -243, -241, -239,
    -237, -234, -231, -229, -226, -223, -220, -216, -213, -209, -206, -202, -198, -194, -190, -185,
    -181, -177, -172, -167, -162, -157, -152, -147, -142, -137, -132, -126, -121, -115, -109, -104,
     -98,  -92,  -86,  -80,  -74,  -68,  -62,  -56,  -50,  -44,  -38,  -31,  -25,  -19,  -13,   -6,
};

// clockwise from 3 o'clock, drawn in reverse: the last card first, each card under the next
static void draw_circle(const gfx_strip_t* strip, gfx_slice_t* mask) {
    // the tallest circle that keeps every card on screen, and round on a 4:3 monitor:
    // rx = ry x (width / height) x (3 / 4), 192 x 80 on CGA
    int16_t ry = (GFX_SCREEN_HEIGHT - mask->height) / 2;
    int16_t rx = (int16_t)((int32_t)ry * GFX_SCREEN_WIDTH * 3 / (GFX_SCREEN_HEIGHT * 4L));
    for (uint16_t i = DEMO_CARDS; i-- > 0; ) {
        uint16_t n = (i < DEMO_FACES) ? i : i - DEMO_FACES + DEMO_BACK_FIRST;   // skip cells 52 and 53
        uint8_t a = (uint8_t)((i * 256u) / DEMO_CARDS);                         // 256 to a full turn
        gfx_slice_t* card = gfx_strip_slice(strip, n);
        if (!card) return;
        int16_t x = GFX_SCREEN_WIDTH / 2  + (int16_t)(((int32_t)rx * DEMO_SIN[(uint8_t)(a + 64)]) >> 8);
        int16_t y = GFX_SCREEN_HEIGHT / 2 + (int16_t)(((int32_t)ry * DEMO_SIN[a]) >> 8);
        gfx_blit_draw(card->blocks, mask->blocks,
                      GFX_POINT(x - card->width / 2, y - card->height / 2), card->width, card->height);
        gfx_slice_free(card);
    }
}

void demo_circle() {
    gfx_mode_t old;
    gfx_slice_t* mask;
    gfx_strip_t* strip;
    gfx_bmp_t* bmp;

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
        draw_circle(strip, mask);
        getchar();
        gfx_leave(old);
        gfx_slice_free(mask);
    }
    gfx_strip_free(strip);              // frees bmp too
}
