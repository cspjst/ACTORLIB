/**
 * The hand cursor following the mouse, or the arrow keys. Written by Claude.
 */
#ifndef DEMO_MOUSE_H
#define DEMO_MOUSE_H

/**
 * the hand from CURSORS.PBM as an actor_cursor_stateful_t, over grey, moved by an actor_mover_mouse_t, or by an
 * actor_mover_keyboard_t if there is no mouse
 * + K changes to the arrow keys and M back to the mouse: only the cursor's mover changes
 * + a click, or Space, leaves one mark where the button goes down and another where it comes up
 * + the hand is a fist while a button is down, and an hourglass after B, until B again
 * + the fingertip reaches every corner, and the rest of the hand hangs off the edge
 * + ESC leaves, and prints the frames a second
 * run from bin/, needs ..\img\CURSORS.PBM and .POS; for the mouse, a driver, e.g. MOUSE.COM
 */
void demo_mouse();

#endif
