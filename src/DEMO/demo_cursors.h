/**
 * The cursor strip, block pasted for review. Written by Claude.
 */
#ifndef DEMO_CURSORS_H
#define DEMO_CURSORS_H

/**
 * the 5 cursor image and mask pairs from CURSORS.PBM, block pasted, unmasked, in the centre of the screen:
 * a row of images, and under each its mask, so each pair can be judged as drawn
 * first prints what FXPLIB costs: the time to work out one cursor's position with fxp_cos, fxp_sin and fxp_mul
 * then, after ENTER, the 5 cursors as actor_cursor_t actors on a stage actor, masked over white, evenly spaced
 * round a circle and turning, each hotspot placed live every frame and the stage painted; afterwards prints the
 * frames a second; ENTER stops them where they are, and ENTER again leaves
 * run from bin/, needs ..\img\CURSORS.PBM and ..\img\CURSORS.POS
 * waits for ENTER before changing mode
 */
void demo_cursors();

#endif
