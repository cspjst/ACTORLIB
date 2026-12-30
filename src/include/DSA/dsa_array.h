/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * fixed capacity arrays, header only
 *
 * A compatible user array is any struct with the fields:
 *  + values
 *  + size
 *  + capacity
 * dsa_array_append works on any such struct, whatever the element type
 * @note the caller supplies the storage: static char buf[16]; dsa_char_array_t a = {buf, 0, 16};
 */
#ifndef DSA_ARRAY_H
#define DSA_ARRAY_H

#include <stdbool.h>
#include <stdlib.h>

// 3 basic examples, declare other element types the same way

typedef struct {
    char*   values;
    size_t  size;
    size_t  capacity;
} dsa_char_array_t;

typedef struct {
    int*    values;
    size_t  size;
    size_t  capacity;
} dsa_int_array_t;

typedef struct {
    void**  values;
    size_t  size;
    size_t  capacity;
} dsa_void_ptr_array_t;

/**
 * append val to the end of arr, a struct, @note not a pointer to one
 * true if appended, false if full
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_array_append(arr, val)                                  \
    ((arr).size == (arr).capacity ? false :                         \
    ((arr).values[(arr).size++] = (val), true))

#endif
