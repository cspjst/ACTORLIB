/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#ifndef ACTOR_CURSOR_H
#define ACTOR_CURSOR_H

#include "../GFX/gfx.h"
#include "../include/MOUSE/mouse_types.h"

typedef struct {
    gfx_slice_t*    cursor;         // cursor bitmap
    gfx_slice_t*    mask;           // mask bitmap
    gfx_point_t     mpos;           // mouse position
    gfx_point_t     dpos;           // hotspot
    mouse_position_and_button_status_t status;
} actor_cursor_t;

actor_cursor_t* actor_cursor_new(gfx_strip_t* bmp);

void actor_cursor_free(actor_cursor_t* cursor);

void actor_cursor_init(actor_cursor_t* cursor, gfx_strip_t* bmp);

//void actor_cursor_deinit(actor_cursor_t* cursor)

void actor_cursor_update(actor_cursor_t* cursor);

uint32_t actor_cursor_load_pbm(const char* bitmap_path, const char* hotspot_path);

#endif
