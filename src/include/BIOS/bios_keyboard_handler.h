/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * a keyboard interrupt handler (INT 9): which keys are held down now
 * INT 16h only reports what was typed: one press, a pause, then repeats, and nothing when a key is let go
 * + each key is passed on to the BIOS too, so bios_keyboard_services.h works as before
 * + any number of keys can be down at once, as far as the keyboard itself allows
 * + keys are places on the keyboard, not characters: see bios_keyboard_scan_codes.h. Keys an AT keyboard doubles, such
 *   as the two sets of arrows, count as one
 *
 *  bios_keyboard_handler_install();
 *  while (playing) {
 *      if (bios_is_key_down(SCAN_LEFT)) x -= 2;        // for as long as it is held
 *      bios_keyboard_flush();                          // unless you read what is typed
 *  }
 *  bios_keyboard_handler_remove();
 *
 * @note the handler must not outlive the program, or the next key crashes the machine. So it also removes itself when
 *  DOS ends the program, however that comes about: return, exit, a failed assert, Ctrl-C or a divide error
 */
#ifndef BIOS_KEYBOARD_HANDLER_H
#define BIOS_KEYBOARD_HANDLER_H

#include <stdbool.h>
#include <stdint.h>

#include "bios_keyboard_scan_codes.h"

/**
 * start watching the keys; all of them count as up until they are next pressed
 * @note does nothing if it is already installed
 */
void bios_keyboard_handler_install();

/**
 * stop watching, and give the interrupt back; every key then counts as up
 * @return false if another program has taken the interrupt since: the handler stays, as removing it would cut that off
 * @note does nothing if it isn't installed
 */
bool bios_keyboard_handler_remove();

/**
 * is key held down now? For movement
 */
bool bios_is_key_down(bios_keyboard_scan_code_t key);

/**
 * throw away whatever has been typed but not read
 * @note the BIOS keeps 15 keys, then beeps at each one more: call this once a frame if you don't read them
 */
void bios_keyboard_flush();

#endif
