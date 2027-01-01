/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * One set of graphics names for every adapter, so the actor code never names one.
 * Include only this file. A build define picks the adapter, whose mapping file
 * #defines every name below as that adapter's own:
 *   GFX_CGA     gfx_cga.h, CGA mode 6, 640 x 200, via CGALIB
 *
 * types
 *   gfx_mode_t      video mode, as returned by gfx_enter
 *   gfx_point_t     union: .x and .y, or .u packed, as the blits and blocks take it
 *   gfx_dim_t       union: .w and .h, or .u packed
 *   gfx_rect_t      union: .dim and .point, or .u packed as one 64 bit value
 *   gfx_bmp_t       bitmap with its preshifts
 *   gfx_strip_t     a bitmap cut into cells of equal height, owns the bitmap
 *   gfx_slice_t     a view of one cell, owns nothing: .blocks .width .height .block_size
 *
 * constants and macros
 *   GFX_SCREEN_WIDTH, GFX_SCREEN_HEIGHT     pixels
 *   GFX_SCREEN_BYTES                        buffer size for gfx_screen_copy / _paste
 *   GFX_BLOCK_BYTES(w, h)                   buffer size for gfx_block_copy / _paste, w and h in pixels
 *   GFX_POINT(x, y)                         packed position, same value as gfx_point_t .u
 *   GFX_DIM(w, h)                           packed size, same value as gfx_dim_t .u
 *   GFX_SYNC_RACE                           gfx_sync_area cutoff for one moving 40 x 40 actor
 *   GFX_SYNC_CHASE                          gfx_sync_area cutoff if gfx_sync_can_race returns 0
 *
 * mode
 *   gfx_mode_t gfx_enter()                  enter graphics, clears the screen, returns the old mode
 *   gfx_leave(gfx_mode_t old)               back to the old mode
 *
 * sync
 *   gfx_sync()                              wait for the start of vertical retrace
 *   gfx_sync_area(top, bottom, cutoff)      wait until lines top .. bottom - 1 can be updated without tearing
 *   gfx_sync_can_race()                     call once after gfx_enter to choose the cutoff
 *   bool gfx_sync_vga_init()                call once after gfx_enter: is it a VGA?
 *   gfx_sync_area_vga(top, bottom, cutoff)  if so, use this for gfx_sync_area: a VGA's beam is quicker to the top
 *
 * screen
 *   gfx_cls()
 *   gfx_fill_rows(even, odd)                a word pattern for the even rows, another for the odd
 *   gfx_screen_copy(buf)                    VRAM to buf
 *   gfx_screen_paste(buf)                   buf to VRAM
 *
 * blocks, for the save-under
 *   gfx_block_copy(buf, p, w, h)            VRAM to buf
 *   gfx_block_paste(buf, p, w, h)           buf to VRAM
 *   gfx_block_paste_copy(buf, p_old, p_new, w, h)
 *
 * blit
 *   gfx_blit_draw(bmps, masks, p, w, h)     AND the mask, OR the image, at any pixel
 *
 * bitmaps, strips and slices
 *   gfx_bmp_load_raw(path)                  gfx_bmp_free(bmp)
 *   gfx_bmp_load_pbm(path, block_count)     a PBM (P4) file into block 0, as stored: PBM 1 is black
 *   gfx_strip_new(bmp, cell_height)         gfx_strip_load_raw(path)    gfx_strip_free(strip)
 *   gfx_strip_slice(strip, n)
 *   gfx_slice_new(bmp, y, height)           gfx_slice_free(slice)
 *
 * p is a packed position. No routine clips: keep within the screen.
 */
#ifndef GFX_H
#define GFX_H

#if defined(GFX_CGA)
#include "gfx_cga.h"
#else
#error no graphics adapter: build with GFX_CGA defined
#endif

// a mapping file must supply every name
#if !defined(gfx_mode_t) || !defined(gfx_point_t) || !defined(gfx_dim_t) || !defined(gfx_rect_t) \
 || !defined(gfx_bmp_t) || !defined(gfx_strip_t) || !defined(gfx_slice_t)
#error the adapter mapping is missing a type
#endif
#if !defined(GFX_SCREEN_WIDTH) || !defined(GFX_SCREEN_HEIGHT) || !defined(GFX_SCREEN_BYTES) \
 || !defined(GFX_BLOCK_BYTES) || !defined(GFX_POINT) || !defined(GFX_DIM) \
 || !defined(GFX_SYNC_RACE) || !defined(GFX_SYNC_CHASE)
#error the adapter mapping is missing a constant or macro
#endif
#if !defined(gfx_enter) || !defined(gfx_leave) \
 || !defined(gfx_sync) || !defined(gfx_sync_area) || !defined(gfx_sync_can_race) \
 || !defined(gfx_sync_vga_init) || !defined(gfx_sync_area_vga) \
 || !defined(gfx_cls) || !defined(gfx_fill_rows) || !defined(gfx_screen_copy) || !defined(gfx_screen_paste) \
 || !defined(gfx_block_copy) || !defined(gfx_block_paste) || !defined(gfx_block_paste_copy) \
 || !defined(gfx_blit_draw)
#error the adapter mapping is missing a mode, sync, screen, block or blit call
#endif
#if !defined(gfx_bmp_load_raw) || !defined(gfx_bmp_load_pbm) || !defined(gfx_bmp_free) \
 || !defined(gfx_strip_new) || !defined(gfx_strip_load_raw) || !defined(gfx_strip_free) \
 || !defined(gfx_strip_slice) || !defined(gfx_slice_new) || !defined(gfx_slice_free)
#error the adapter mapping is missing a bitmap, strip or slice call
#endif

#endif
