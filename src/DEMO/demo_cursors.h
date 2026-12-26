/**
 * The cursor strip, block pasted for review. Written by Claude.
 */
#ifndef DEMO_CURSORS_H
#define DEMO_CURSORS_H

/**
 * the 5 cursor image and mask pairs from CURSORS.PBM, block pasted, unmasked, in the centre of the screen:
 * a row of images, and under each its mask, so each pair can be judged as drawn
 * then, after ENTER, the 5 cursors masked over white, evenly spaced round a circle and turning;
 * ENTER stops them where they are, and ENTER again leaves
 * run from bin/, needs ..\img\CURSORS.PBM
 * waits for ENTER before changing mode
 */
void demo_cursors();

#endif
