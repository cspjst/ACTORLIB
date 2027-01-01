/**
 * The cursor strip, block pasted for review. Written by Claude.
 */
#ifndef DEMO_CURSORS_H
#define DEMO_CURSORS_H

/**
 * the 5 cursor image and mask pairs from CURSORS.PBM, block pasted, unmasked, in the centre of the screen:
 * a row of images, and under each its mask, so each pair can be judged as drawn
 * first prints what moving costs: the time to place one cursor, the stage's orbit working it out with FXPLIB
 * then, after ENTER, the 5 cursors as actor_cursor_simple_t actors, children of a stage actor whose move handler is an
 * orbit, masked over white, evenly spaced round it and turning, the stage updated and painted each frame; afterwards prints the
 * frames a second; ENTER stops them where they are, and ENTER again leaves
 * run from bin/, needs ..\img\CURSORS.PBM and ..\img\CURSORS.POS
 * waits for ENTER before changing mode
 */
void demo_cursors();

#endif
