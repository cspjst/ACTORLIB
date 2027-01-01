/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * a set of cursors: the art that cursors are made from, each with its image, its mask and its hotspot kept together
 * + loaded from two files: a picture, and a list of hotspots, since a picture file has no safe place for them
 * + the picture (.PBM, binary P4) is a strip of cells, one above the other: an image, its mask, the next image, ...
 *   leave room at the right of each cell for it to be shifted 7 pixels, e.g. an 8 pixel cursor in a 16 pixel cell
 * + the hotspots (.POS, text) are one to a line, across then down from the cell's top left, e.g. 3 1
 * + many cursors can share a set, so the files are read, and the art shifted, only once
 */
#ifndef ACTOR_CURSOR_SET_H
#define ACTOR_CURSOR_SET_H

#include <stdint.h>

#include "../GFX/gfx.h"

typedef struct {
    gfx_strip_t*    strip;      // owned: cell 2n is the image of cursor n, and 2n + 1 its mask, ready to draw
    gfx_point_t*    hotspots;   // owned: count of them
    uint16_t        count;      // how many cursors
} actor_cursor_set_t;

/**
 * load a set from a picture whose cells are cell_height rows, and its hotspots
 * there must be exactly one hotspot for each image and mask, and it must be inside the cell
 * @return the set, or NULL and errno set: EINVAL if the two files don't fit each other, or cell_height
 */
actor_cursor_set_t* actor_cursor_set_load_pbm(const char* pbm_path, const char* pos_path, uint16_t cell_height);

/**
 * free set and its art
 * @note accepts NULL
 * @warn free the cursors made from it first: they are still using its art
 */
void actor_cursor_set_free(actor_cursor_set_t* set);

#endif
