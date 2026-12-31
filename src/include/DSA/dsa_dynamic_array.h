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
 * dsa_dynamic_array_push_back, _get, _put, _back, _pop_back, _remove, _clear, _for_each, _free and _free_pointees
 * work on any such struct, whatever the element type
 * @note start an array zeroed, = {0}: realloc of NULL allocates the first block
 * @warn the caller frees the array when done, with dsa_dynamic_array_free or _free_pointees
 */
#ifndef DSA_DYNAMIC_ARRAY_H
#define DSA_DYNAMIC_ARRAY_H

#include <assert.h>
#include <stdbool.h>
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
#define dsa_dynamic_array_push_back(arr, val) do {     \
    if ((arr).size == (arr).capacity) {     \
        if (!(arr).capacity) (arr).capacity = DSA_DYNAMIC_ARRAY_DEFAULT_CAPACITY;    \
        else (arr).capacity *= 2;           \
        (arr).values = realloc((arr).values, (arr).capacity * sizeof(*(arr).values));   \
        assert((arr).values);               \
    }                                       \
    (arr).values[(arr).size++] = val;       \
} while (0)

/**
 * free the storage of arr, a struct, @note not a pointer to one
 * leaves arr zeroed, as {0}, so it can be appended to again
 * @note safe on an array never appended to, or already freed
 * @warn arr is evaluated more than once, so it must have no side effects
 * @warn an array of pointers: frees the array, not what its elements point to, see dsa_dynamic_array_free_pointees
 */
#define dsa_dynamic_array_free(arr) do {    \
    free((arr).values);                     \
    (arr).values = NULL;                    \
    (arr).size = (arr).capacity = 0;        \
} while (0)

/**
 * call free_pointee on each element of arr, last to first, then free arr, a struct, @note not a pointer to one
 * free_pointee is any function or macro that takes one element: free, or your own thing_free
 * @warn arr is evaluated more than once, so it must have no side effects
 * @warn every element must be safe to free, and in the array only once
 */
#define dsa_dynamic_array_free_pointees(arr, free_pointee) do { \
    while ((arr).size) {                                        \
        --(arr).size;                                           \
        free_pointee((arr).values[(arr).size]);                 \
    }                                                           \
    dsa_dynamic_array_free(arr);                                \
} while (0)

/**
 * loop over arr, a struct, @note not a pointer to one, first to last
 * it is declared as a type*, pointing at each element in turn: read or change it as *it
 * followed by a statement or block, as for; break and continue work as usual
 * @warn arr is evaluated more than once, so it must have no side effects
 * @warn don't append to arr or free it in the loop: the elements may move
 */
#define dsa_dynamic_array_for_each(type, it, arr) \
    for (type* it = (arr).values; it != (arr).values + (arr).size; ++it)

/**
 * the value of element i of arr, a struct, @note not a pointer to one
 * @note asserts if i is out of range
 * @warn arr and i are evaluated more than once, so they must have no side effects
 */
#define dsa_dynamic_array_get(arr, i) \
    (assert((i) < (arr).size), (arr).values[i])

/**
 * replace element i of arr, a struct, @note not a pointer to one, with val
 * true if replaced, false if i is out of range: put never adds an element, see dsa_dynamic_array_push_back
 * @warn arr and i are evaluated more than once, so they must have no side effects
 */
#define dsa_dynamic_array_put(arr, i, val) \
    ((i) < (arr).size ? ((arr).values[i] = (val), true) : false)

/**
 * copy the last element of arr, a struct, @note not a pointer to one, to *out and leave it in the array
 * true if copied, false if empty and *out is unchanged
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_dynamic_array_back(arr, out) \
    ((arr).size == 0 ? false : (*(out) = (arr).values[(arr).size - 1], true))

/**
 * copy the last element of arr, a struct, @note not a pointer to one, to *out and remove it
 * true if removed, false if empty and *out is unchanged
 * @note with push_back, makes arr a stack
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_dynamic_array_pop_back(arr, out) \
    ((arr).size == 0 ? false : (*(out) = (arr).values[--(arr).size], true))

/**
 * remove element i of arr, a struct, @note not a pointer to one, by moving the last element into its place
 * true if removed, false if i is out of range
 * @warn does not keep the order
 * @warn arr and i are evaluated more than once, so they must have no side effects
 * @warn in a for_each the element moved into the gap is skipped: loop down from size - 1 by index instead
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_dynamic_array_remove(arr, i) \
    ((i) < (arr).size ? (--(arr).size, (arr).values[i] = (arr).values[(arr).size], true) : false)

/**
 * empty arr, a struct, @note not a pointer to one, keeping its storage for reuse
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_dynamic_array_clear(arr) ((arr).size = 0)

#endif
