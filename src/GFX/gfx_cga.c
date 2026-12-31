/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "gfx_cga.h"

#include <errno.h>
#include <stddef.h>
#include <stdio.h>

#include "../include/CGA/HI/cga_hi_bmp_rotate.h"
#include "../include/CGA/HI/cga_hi_bmp_transform.h"

gfx_bmp_t* gfx_bmp_optimise(gfx_bmp_t* bmp) {
    if (!bmp || !bmp->blocks[0]) { errno = EINVAL; goto error; }
    bmp->block_count = CGA_HI_BMP_MAX_BLOCKS;
    for (uint16_t i = 1; i < CGA_HI_BMP_MAX_BLOCKS; ++i)
        if (!cga_hi_bmp_alloc_block(bmp, i)) goto error;
    if (!cga_hi_bmp_invert(bmp->blocks[0], bmp->blocks[0], bmp->block_size)) goto error;
    if (!cga_hi_bmp_rotate_right_all(bmp)) goto error;
    return bmp;

error:
    perror(__FUNCTION__);
    return NULL;
}
