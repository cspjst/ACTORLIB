/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2027 Jeremy Simon Thornton
 *
 * a mouse handler: has the driver call a subroutine of yours as soon as something happens, such as a button going down
 * + it is INT 33,C, and also takes the subroutine away again when the program ends, or the driver would go on calling
 *   into a program that is no longer there
 * + that is done however DOS ends the program: return, exit, a failed assert, Ctrl-C or a divide error
 * @note the subroutine is called inside the driver's interrupt, as INT 33,C in mouse_services.c describes. Write it in
 *  assembly: return with RETF, keep every register, load DS before naming a variable, and make no DOS calls
 */
#ifndef MOUSE_HANDLER_H
#define MOUSE_HANDLER_H

#include <stdint.h>

/**
 * have the driver call subroutine for each event in mask, e.g. MOUSE_EVENT_LEFT_PRESSED | MOUSE_EVENT_LEFT_RELEASED
 * @note a reset, INT 33,0 or INT 33,21, takes it away: reset first, then install. Install again after a later reset
 * @warn there must be a mouse driver: see mouse_reset_get_installed_flag
 */
void mouse_handler_install(uint16_t mask, void (__far* subroutine)());

/**
 * stop the driver calling
 * @note does nothing if nothing is installed
 */
void mouse_handler_remove();

#endif
