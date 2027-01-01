/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 */
#include "actor_cursor_set.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

// exactly count hotspots, each inside a w x h cell, and nothing after them
static int read_hotspots(FILE* f, gfx_point_t* hotspots, uint16_t count, uint16_t w, uint16_t h) {
    int x, y;
    for (uint16_t i = 0; i < count; ++i) {
        if (fscanf(f, "%d %d", &x, &y) != 2) return 0;
        if (x < 0 || y < 0 || x >= (int)w || y >= (int)h) return 0;
        hotspots[i].x = (uint16_t)x;
        hotspots[i].y = (uint16_t)y;
    }
    return fscanf(f, "%d", &x) == EOF;
}

static gfx_strip_t* load_strip(const char* path, uint16_t cell_height) {
    gfx_strip_t* strip;
    gfx_bmp_t* bmp = gfx_bmp_load_pbm(path, 1);
    if (!bmp) return NULL;
    if (!gfx_bmp_optimise(bmp)) { gfx_bmp_free(bmp); return NULL; }
    strip = gfx_strip_new(bmp, cell_height);
    if (!strip) gfx_bmp_free(bmp);              // else the strip owns it
    return strip;
}

actor_cursor_set_t* actor_cursor_set_load_pbm(const char* pbm_path, const char* pos_path, uint16_t cell_height) {
    actor_cursor_set_t* set = NULL;
    FILE* f = NULL;
    int ok, err;

    if (!pbm_path || !pos_path || !cell_height) { errno = EINVAL; goto error; }
    f = fopen(pos_path, "r");                   // first, as it is quick to fail: the art takes a while on an XT
    if (!f) {
        err = errno;                            // printing may change it
        fprintf(stderr, "file \"%s\" cannot be opened\n", pos_path);
        errno = err;
        goto error;
    }
    set = calloc(1, sizeof(*set));
    if (!set) { errno = ENOMEM; goto error; }
    set->strip = load_strip(pbm_path, cell_height);
    if (!set->strip) goto error;
    if (!set->strip->cell_count || set->strip->cell_count & 1) { errno = EINVAL; goto error; }  // an image, no mask
    set->count = set->strip->cell_count / 2;
    set->hotspots = malloc(set->count * sizeof(*set->hotspots));
    if (!set->hotspots) { errno = ENOMEM; goto error; }
    ok = read_hotspots(f, set->hotspots, set->count, set->strip->bmp->width, cell_height);
    if (!ok) {
        fprintf(stderr, "file \"%s\" needs %u hotspots, each inside its cell\n", pos_path, set->count);
        errno = EINVAL;
        goto error;
    }
    fclose(f);
    return set;

error:
    perror(__FUNCTION__);
    if (f) fclose(f);
    actor_cursor_set_free(set);
    return NULL;
}

void actor_cursor_set_free(actor_cursor_set_t* set) {
    if (!set) return;
    gfx_strip_free(set->strip);
    free(set->hotspots);
    free(set);
}
