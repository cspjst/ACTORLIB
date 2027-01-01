/**
 * The hand cursor following the mouse. Written by Claude.
 */
#ifndef DEMO_MOUSE_H
#define DEMO_MOUSE_H

/**
 * the hand from CURSORS.PBM as an actor_cursor_simple_t, moved by an actor_mover_mouse_t, over grey
 * + the fingertip reaches every corner, and the rest of the hand hangs off the edge
 * + any key leaves, and prints the frames a second
 * run from bin/, needs ..\img\CURSORS.PBM and .POS, and a mouse driver, e.g. MOUSE.COM
 */
void demo_mouse();

#endif
