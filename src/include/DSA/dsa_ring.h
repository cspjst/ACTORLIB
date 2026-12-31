/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * fixed capacity ring buffers, first in first out, header only
 *
 * A compatible user ring is any struct with the fields:
 *  + slots
 *  + head
 *  + tail
 *  + capacity
 * dsa_ring_offer, _peek and _poll work on any such struct, whatever the element type
 * head and tail run free and are masked on use, so tail - head is the element count
 * @note a slot is a place in the buffer, not in the queue: slots[0] is not the next out, use the macros
 * @note the caller supplies the storage: static char buf[16]; dsa_char_ring_t r = dsa_ring_make(buf);
 * @warn capacity must be a power of 2, at most 32768
 */
#ifndef DSA_RING_H
#define DSA_RING_H

#include <stdbool.h>
#include <stdlib.h>

// 2 basic examples, declare other element types the same way

typedef struct {
    char*   slots;
    size_t  head;
    size_t  tail;
    size_t  capacity;
} dsa_char_ring_t;

/**
 * shared with an interrupt handler, one side only offers and the other only polls
 * @note needs no CLI: each side writes only its own index, after the element is copied
 * @warn not safe if both sides offer, or both poll
 */
typedef struct {
    volatile char*  slots;
    volatile size_t head;
    volatile size_t tail;
    size_t          capacity;
} dsa_isr_char_ring_t;

/**
 * initialiser for an empty ring on buf, taking the capacity from its size
 * @warn buf must be the array itself, not a pointer to it, and its size a power of 2
 * @warn only where the ring is declared: r = dsa_ring_make(buf) later on does not compile
 */
#define dsa_ring_make(buf)   {(buf), 0, 0, sizeof(buf) / sizeof((buf)[0])}

/**
 * add val at the tail of ring, a struct, @note not a pointer to one
 * true if added, false if full
 * @warn ring is evaluated more than once, so it must have no side effects
 */
#define dsa_ring_offer(ring, val)                                   \
    ((ring).tail - (ring).head == (ring).capacity ? false :         \
    ((ring).slots[(ring).tail & ((ring).capacity - 1)] = (val),     \
    (ring).tail++, true))

/**
 * copy the head of ring, a struct, @note not a pointer to one, to *out and leave it in the ring
 * true if copied, false if empty and *out is unchanged
 * @warn ring is evaluated more than once, so it must have no side effects
 */
#define dsa_ring_peek(ring, out)                                    \
    ((ring).tail == (ring).head ? false :                           \
    (*(out) = (ring).slots[(ring).head & ((ring).capacity - 1)], true))

/**
 * copy the head of ring, a struct, @note not a pointer to one, to *out and remove it
 * true if removed, false if empty and *out is unchanged
 * @warn ring is evaluated more than once, so it must have no side effects
 */
#define dsa_ring_poll(ring, out)                                    \
    ((ring).tail == (ring).head ? false :                           \
    (*(out) = (ring).slots[(ring).head & ((ring).capacity - 1)],    \
    (ring).head++, true))

#endif
