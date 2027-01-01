/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * gfx_ names for CGA mode 6, 640 x 200, 1 bit per pixel, via CGALIB
 * @note included by gfx.h when GFX_CGA is defined, don't include it directly
 */
#ifndef GFX_CGA_H
#define GFX_CGA_H

#include <stdint.h>

#include "../include/CGA/cga_constants.h"
#include "../include/CGA/cga_sync.h"
#include "../include/CGA/cga_sync_vga.h"
#include "../include/CGA/cga_types.h"
#include "../include/CGA/cga_vram.h"
#include "../include/CGA/HI/cga_hi_blit.h"
#include "../include/CGA/HI/cga_hi_bmp.h"
#include "../include/CGA/HI/cga_hi_bmp_pbm.h"
#include "../include/CGA/HI/cga_hi_bmp_slice.h"
#include "../include/CGA/HI/cga_hi_bmp_strip.h"
#include "../include/CGA/HI/cga_hi_bound.h"
#include "../include/CGA/HI/cga_hi_cls.h"
#include "../include/ENV/env_video_mode.h"

// types
#define gfx_mode_t              bios_video_mode_t
#define gfx_point_t             cga_point_t
#define gfx_dim_t               cga_dim_t
#define gfx_rect_t              cga_rect_t
#define gfx_bmp_t               cga_hi_bmp_t
#define gfx_strip_t             cga_hi_bmp_strip_t
#define gfx_slice_t             cga_hi_bmp_slice_t
#define gfx_bounder_t           cga_hi_bounder_t

// screen
#define GFX_SCREEN_WIDTH        (CGA_BYTES_PER_ROW * 8)
#define GFX_SCREEN_HEIGHT       CGA_ROWS_PER_SCREEN
#define GFX_SCREEN_BYTES        CGA_SCREEN_BYTES

// 1 bit per pixel, rows rounded up to whole bytes
#define GFX_BLOCK_BYTES(w, h)   ((((w) + 7u) >> 3) * (h))

// y in the high word, x in the low word
#define GFX_POINT(x, y)         (((uint32_t)(uint16_t)(y) << 16) | (uint16_t)(x))

// h in the high word, w in the low word
#define GFX_DIM(w, h)           (((uint32_t)(uint16_t)(h) << 16) | (uint16_t)(w))

// gfx_sync_area cutoffs, for one 40 x 40 actor at 6.3 ms per frame on a 4.77 MHz XT
// recompute GFX_SYNC_RACE for a longer update: see cga_sync_area
#define GFX_SYNC_RACE           70
#define GFX_SYNC_CHASE          0xFFFF

// mode
#define gfx_enter()             env_set_video_mode(BIOS_CGA_GRAPHICS_MONOCHROME_640X200)
#define gfx_leave(old)          env_set_video_mode(old)

// sync
#define gfx_sync                cga_sync
#define gfx_sync_area           cga_sync_area
#define gfx_sync_can_race       cga_sync_can_race
#define gfx_sync_vga_init       cga_sync_vga_init
#define gfx_sync_area_vga       cga_sync_area_vga

// screen
#define gfx_cls                 cga_hi_cls
#define gfx_fill_rows           cga_fill_vram_banks     // even bank, odd bank
#define gfx_screen_copy         cga_hi_screen_copy
#define gfx_screen_paste        cga_hi_screen_paste

// blocks
#define gfx_block_copy          cga_hi_block_copy
#define gfx_block_paste         cga_hi_block_paste
#define gfx_block_paste_copy    cga_hi_block_paste_copy

// blit: the mask and image blocks must share a segment, as slices of one strip do
#define gfx_blit_draw           cga_hi_blit_draw

// drawing over the edges of the screen: give the blit and its save-under the same bounder
#define gfx_bound_hang          cga_hi_bound_hang       // cut off at the edges
#define gfx_bound_torus         cga_hi_bound_torus      // wrapped round to the opposite edge
#define gfx_blit_draw_bound     cga_hi_blit_draw_bound
#define gfx_block_copy_bound    cga_hi_block_copy_bound
#define gfx_block_paste_bound   cga_hi_block_paste_bound

// bitmaps, strips and slices
#define gfx_bmp_load_raw        cga_hi_bmp_load_raw
#define gfx_bmp_load_pbm        cga_hi_bmp_load_pbm
#define gfx_bmp_free            cga_hi_bmp_free
#define gfx_strip_new           cga_hi_bmp_strip_new
#define gfx_strip_load_raw      cga_hi_bmp_strip_load_raw
#define gfx_strip_free          cga_hi_bmp_strip_free
#define gfx_strip_slice         cga_hi_bmp_strip_slice
#define gfx_slice_new           cga_hi_bmp_slice_new
#define gfx_slice_free          cga_hi_bmp_slice_free

/**
 * optimise a bitmap loaded by gfx_bmp_load_pbm for gfx_blit_draw, in place:
 * + invert block 0, as PBM 1 is black and CGA 1 is white
 * + fill blocks 1..7 with block 0 rotated right 1..7 pixels, so x mod 8 picks the block
 * @see cga_hi_bmp_invert and cga_hi_bmp_rotate_right_all, which do the two steps
 */
gfx_bmp_t* gfx_bmp_optimise(gfx_bmp_t* bmp);

#endif
