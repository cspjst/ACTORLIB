/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * growable arrays on the heap, header only
 *
 * A compatible user array is any struct with the fields:
 *  + values
 *  + size
 *  + capacity
 * dsa_dynamic_array_append works on any such struct, whatever the element type
 * @note start an array zeroed, = {0}: realloc of NULL allocates the first block
 * @warn the caller frees values when done
 */
#ifndef DSA_DYNAMIC_ARRAY_H
#define DSA_DYNAMIC_ARRAY_H

#include <assert.h>
#include <stdlib.h>

#define DSA_DYNAMIC_ARRAY_DEFAULT_CAPACITY  256     // elements allocated on the first append

// 3 basic examples, declare other element types the same way

typedef struct {
    char*   values;
    size_t  size;
    size_t  capacity;
} dsa_dynamic_char_array_t;

typedef struct {
    int*    values;
    size_t  size;
    size_t  capacity;
} dsa_dynamic_int_array_t;

typedef struct {
    void**  values;
    size_t  size;
    size_t  capacity;
} dsa_dynamic_void_ptr_array_t;

/**
 * append val to the end of arr, a struct, @note not a pointer to one
 * capacity starts at DSA_DYNAMIC_ARRAY_DEFAULT_CAPACITY and then doubles
 * @warn arr is evaluated more than once, so it must have no side effects
 * @note asserts if realloc fails
 * @warn size_t is 16 bits: growing past 32768 bytes wraps the byte count,
 * @note keep an array to at most 32768 chars, 16384 ints or 8192 far pointers
 */
#define dsa_dynamic_array_append(arr, val) do {     \
    if ((arr).size == (arr).capacity) {     \
        if (!(arr).capacity) (arr).capacity = DSA_DYNAMIC_ARRAY_DEFAULT_CAPACITY;    \
        else (arr).capacity *= 2;           \
        (arr).values = realloc((arr).values, (arr).capacity * sizeof(*(arr).values));   \
        assert((arr).values);               \
    }                                       \
    (arr).values[(arr).size++] = val;       \
} while (0)

#endif
