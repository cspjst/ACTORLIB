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
 * dsa_array_push_back, _get, _put, _back, _pop_back, _remove, _clear and _for_each work on any such struct, whatever the element type
 * @note the caller supplies the storage: static char buf[16]; dsa_char_array_t a = dsa_array_make(buf);
 */
#ifndef DSA_ARRAY_H
#define DSA_ARRAY_H

#include <assert.h>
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
 * initialiser for an empty array on buf, taking the capacity from its size
 * @warn buf must be the array itself, not a pointer to it
 * @warn only where the array is declared: a = dsa_array_make(buf) later on does not compile
 */
#define dsa_array_make(buf)  {(buf), 0, sizeof(buf) / sizeof((buf)[0])}

/**
 * append val to the end of arr, a struct, @note not a pointer to one
 * true if appended, false if full
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_array_push_back(arr, val)                               \
    ((arr).size == (arr).capacity ? false :                         \
    ((arr).values[(arr).size++] = (val), true))

/**
 * loop over arr, a struct, @note not a pointer to one, first to last
 * it is declared as a type*, pointing at each element in turn: read or change it as *it
 * followed by a statement or block, as for; break and continue work as usual
 * @warn arr is evaluated more than once, so it must have no side effects
 * @note an element appended in the loop is visited too
 */
#define dsa_array_for_each(type, it, arr) \
    for (type* it = (arr).values; it != (arr).values + (arr).size; ++it)

/**
 * the value of element i of arr, a struct, @note not a pointer to one
 * @note asserts if i is out of range
 * @warn arr and i are evaluated more than once, so they must have no side effects
 */
#define dsa_array_get(arr, i) \
    (assert((i) < (arr).size), (arr).values[i])

/**
 * replace element i of arr, a struct, @note not a pointer to one, with val
 * true if replaced, false if i is out of range: put never adds an element, see dsa_array_push_back
 * @warn arr and i are evaluated more than once, so they must have no side effects
 */
#define dsa_array_put(arr, i, val) \
    ((i) < (arr).size ? ((arr).values[i] = (val), true) : false)

/**
 * copy the last element of arr, a struct, @note not a pointer to one, to *out and leave it in the array
 * true if copied, false if empty and *out is unchanged
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_array_back(arr, out) \
    ((arr).size == 0 ? false : (*(out) = (arr).values[(arr).size - 1], true))

/**
 * copy the last element of arr, a struct, @note not a pointer to one, to *out and remove it
 * true if removed, false if empty and *out is unchanged
 * @note with push_back, makes arr a stack
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_array_pop_back(arr, out) \
    ((arr).size == 0 ? false : (*(out) = (arr).values[--(arr).size], true))

/**
 * remove element i of arr, a struct, @note not a pointer to one, by moving the last element into its place
 * true if removed, false if i is out of range
 * @warn does not keep the order
 * @warn arr and i are evaluated more than once, so they must have no side effects
 * @warn in a for_each the element moved into the gap is skipped: loop down from size - 1 by index instead
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_array_remove(arr, i) \
    ((i) < (arr).size ? (--(arr).size, (arr).values[i] = (arr).values[(arr).size], true) : false)

/**
 * empty arr, a struct, @note not a pointer to one, its storage is untouched
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_array_clear(arr) ((arr).size = 0)

#endif
