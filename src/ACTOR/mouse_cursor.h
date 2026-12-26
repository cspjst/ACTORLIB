/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef MOUSE_CURSOR_H
#define MOUSE_CURSOR_H

#include "../GFX/gfx.h"
#include "../include/MOUSE/mouse_types.h"

typedef struct {
    gfx_slice_t*    cursor;         // cursor bitmap
    gfx_slice_t*    mask;           // mask bitmap
    gfx_point_t     mpos;           // mouse position
    gfx_point_t     dpos;           // dx, dy offset
    mouse_position_and_button_status_t status;
} mouse_cursor_t;

mouse_cursor_t* mouse_cursor_new(gfx_strip_t* cursor);

void mouse_cursor_free(mouse_cursor_t* mp);

void mouse_cursor_init(gfx_strip_t* cursor);

void mouse_cursor_update(mouse_cursor_t* mp);

#endif
