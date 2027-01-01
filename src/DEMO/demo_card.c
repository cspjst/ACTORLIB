/**
 * The king of hearts as an actor, moved and timed, after CGALIB's test_hi_blit_drag. Written by Claude.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "demo_card.h"
#include "../GFX/gfx.h"
#include "../ACTOR/actor.h"
#include "../include/BIOS/bios_clock_services.h"

#define ART             "..\\img\\CARDPACK.PBM"
#define RESULTS         "CARDTIME.TXT"
#define CARD_WIDTH      40              // the cell: 32 of card, and 8 spare for shifting it
#define CARD_HEIGHT     40
#define KING_OF_HEARTS  49              // four cells to a rank: spades, hearts, clubs, diamonds
#define MASK            53
#define GREY            0x5555, 0xAAAA
#define TRIPS           2               // there and back, this many times on each path
#define PATHS           3
#define TICKS_PER_DAY   0x1800B0UL
#define US_PER_TICK     54925UL
// higher up than this, let the beam go past before drawing; lower down, draw ahead of it, which needs the card's bottom
// row done before the beam gets there. For about 7 ms to redraw, and 1 ms to move the actor, drawing ahead is safe from
// line 31 on a CGA and 50 on a VGA; these allow for a slower machine
// waiting for the beam keeps up to line 65 on a CGA, but only 46 on a VGA: from there to the cutoff it drops frames
#define CUTOFF_CGA      50
#define CUTOFF_VGA      60

// ---- the card: an actor with a picture ----

typedef struct {
    actor_t base;
    gfx_slice_t* face;                  // owned, as is the mask
    gfx_slice_t* mask;
} king_t;

static void king_paint(actor_t* actor) {
    king_t* king = (king_t*)actor;
    gfx_blit_draw(
        king->face->blocks,
        king->mask->blocks,
        actor->bounds.point.u,          // the paths stay on the screen, so nothing hangs over an edge
        king->face->width,
        king->face->height
    );
}

static void king_deinit(actor_component_t* c) {
    king_t* king = (king_t*)c;
    gfx_slice_free(king->face);
    gfx_slice_free(king->mask);
    actor_deinit(&king->base);
}

static const actor_ftable_t KING_FTABLE = { { king_deinit }, king_paint, actor_base_update };

static king_t* king_new(actor_composite_t* parent, const gfx_strip_t* strip) {
    king_t* king = malloc(sizeof(*king));
    if (!king) return NULL;
    actor_init(&king->base, &KING_FTABLE);
    king->base.bounds.dim.w = CARD_WIDTH - 8;
    king->base.bounds.dim.h = CARD_HEIGHT;
    king->face = gfx_strip_slice(strip, KING_OF_HEARTS);
    king->mask = gfx_strip_slice(strip, MASK);
    if (!king->face || !king->mask) {
        king_deinit((actor_component_t*)king);
        free(king);
        return NULL;
    }
    actor_set_parent(&king->base, parent);
    return king;
}

// ---- its mover: there and back along a line ----

typedef struct {
    actor_mover_t base;
    const char* name;
    int16_t x, y;                       // where it starts
    int16_t dx, dy;                     // each frame
    uint16_t steps;                     // frames to the far end
} shuttle_t;

static void shuttle_move(const actor_mover_t* mover, actor_t* actor, uint16_t tick) {
    const shuttle_t* s = (const shuttle_t*)mover;
    uint16_t n = tick % (2 * s->steps);
    if (n > s->steps) n = 2 * s->steps - n;         // on the way back
    actor_move_to(actor, s->x + s->dx * (int16_t)n, s->y + s->dy * (int16_t)n);
}

static const shuttle_t SHUTTLES[PATHS] = {
    { { shuttle_move }, "horiz",   0, 80, 1, 0, 600 },      // right and left across the middle
    { { shuttle_move }, "vert",  300,  0, 0, 1, 160 },      // down and up
    { { shuttle_move }, "diag",  220,  0, 1, 1, 160 }       // both at once
};

// ---- the runs ----

static uint32_t now() {
    bios_ticks_since_midnight_t t;
    bios_read_system_clock(&t);
    return t;
}

// wait until the rows of a card at ya and at yb can be changed without the beam catching it
static void sync(uint16_t ya, uint16_t yb, uint16_t cutoff, bool is_vga) {
    uint16_t top = ya < yb ? ya : yb;
    uint16_t bottom = (ya < yb ? yb : ya) + CARD_HEIGHT;
    if (is_vga) gfx_sync_area_vga(top, bottom, cutoff);
    else gfx_sync_area(top, bottom, cutoff);
}

// move the card along its mover's path for frames frames, returns the BIOS ticks it took
static uint32_t run(actor_t* stage, actor_t* card, uint16_t frames, bool is_synced, uint16_t cutoff, bool is_vga) {
    static char under[GFX_BLOCK_BYTES(CARD_WIDTH, CARD_HEIGHT)];
    gfx_point_t at;
    uint32_t start, t;
    // 1. the first frame, not timed
    gfx_fill_rows(GREY);
    actor_update(stage, 0);
    at = card->bounds.point;
    gfx_block_copy(under, at.u, CARD_WIDTH, CARD_HEIGHT);
    actor_paint(stage);
    // 2. start as the clock ticks
    t = now();
    while ((start = now()) == t) ;
    // 3. the rest
    for (uint16_t tick = 1; tick <= frames; ++tick) {
        actor_update(stage, tick);
        if (is_synced) sync(at.y, card->bounds.point.y, cutoff, is_vga);
        gfx_block_paste_copy(under, at.u, card->bounds.point.u, CARD_WIDTH, CARD_HEIGHT);
        actor_paint(stage);
        at = card->bounds.point;
    }
    t = now();
    if (t < start) t += TICKS_PER_DAY;
    return t - start;
}

static void report(FILE* f, const uint32_t ticks[PATHS][2], const char* adapter) {
    fprintf(f, "king of hearts, an actor, %s\npath  sync  frames  ticks  fps     us/frame\n", adapter);
    for (int i = 0; i < PATHS; ++i) {
        uint16_t frames = TRIPS * 2 * SHUTTLES[i].steps;
        for (int s = 0; s < 2; ++s) {
            uint32_t t = ticks[i][s] ? ticks[i][s] : 1;
            uint32_t fps10 = frames * 182065UL / (t * 1000UL);
            fprintf(f, "%-5s %-5s %6u  %5lu  %3lu.%lu  %8lu\n",
                SHUTTLES[i].name, s ? "sync" : "free", frames, t, fps10 / 10, fps10 % 10, t * US_PER_TICK / frames);
        }
    }
}

void demo_card() {
    uint32_t ticks[PATHS][2];
    const char* adapter;
    gfx_bmp_t* bmp;
    gfx_strip_t* strip;
    actor_t* stage = NULL;
    king_t* king;
    gfx_mode_t old_mode;
    uint16_t cutoff;
    bool is_vga;
    FILE* f;

    // 1. the art and the actors
    printf("preparing the cards, wait...\n");
    bmp = gfx_bmp_load_pbm(ART, 1);
    if (!bmp) { printf("can't load %s\n", ART); return; }
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return; }      // makes the 7 shifted copies
    strip = gfx_strip_new(bmp, CARD_HEIGHT);
    if (!strip) { gfx_bmp_free(bmp); return; }
    stage = actor_new(NULL);
    if (!stage) goto done;
    king = king_new((actor_composite_t*)stage, strip);
    if (!king) { perror(__FUNCTION__); goto done; }

    // 2. the runs
    printf("the king of hearts, left and right, up and down, and diagonally, %u trips of each\n", TRIPS);
    printf("as fast as it will go, then synced: it takes a minute or two\npress <ENTER> to start\n");
    getchar();
    old_mode = gfx_enter();
    is_vga = gfx_sync_vga_init();
    cutoff = is_vga ? CUTOFF_VGA : gfx_sync_can_race() ? CUTOFF_CGA : GFX_SYNC_CHASE;
    for (int i = 0; i < PATHS; ++i) {
        uint16_t frames = TRIPS * 2 * SHUTTLES[i].steps;
        actor_set_mover(&king->base, &SHUTTLES[i].base);
        ticks[i][0] = run(stage, &king->base, frames, false, cutoff, is_vga);
        ticks[i][1] = run(stage, &king->base, frames, true, cutoff, is_vga);
    }
    gfx_leave(old_mode);

    // 3. the times
    adapter = is_vga ? "VGA" : cutoff == CUTOFF_CGA ? "CGA" : "CGA, chase only";
    report(stdout, ticks, adapter);
    f = fopen(RESULTS, "a");
    if (f) { report(f, ticks, adapter); fprintf(f, "\n"); fclose(f); }
    else perror(RESULTS);
done:
    actor_free(stage);                  // and the king with it
    gfx_strip_free(strip);              // and the bitmap
}
