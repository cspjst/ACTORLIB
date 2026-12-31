/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * fixed capacity arrays, header only
 *
 * A compatible user array is any struct with the fields:
 *  + at
 *  + size
 *  + capacity
 * dsa_array_push_back, _back, _pop_back, _find, _erase, _erase_unordered, _clear and _for_each work on any such struct,
 * whatever the element type
 * @note read or change element i as arr.at[i]
 * @warn at[i] is not checked, unlike at() in C++: keep i below arr.size
 * @note the caller supplies the storage: static char buf[16]; dsa_char_array_t a = dsa_array_make(buf);
 */
#ifndef DSA_ARRAY_H
#define DSA_ARRAY_H

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "dsa_bytes.h"

// 3 basic examples, declare other element types the same way

typedef struct {
    char*   at;
    size_t  size;
    size_t  capacity;
} dsa_char_array_t;

typedef struct {
    int*    at;
    size_t  size;
    size_t  capacity;
} dsa_int_array_t;

typedef struct {
    void**  at;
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
    ((arr).at[(arr).size++] = (val), true))

/**
 * loop over arr, a struct, @note not a pointer to one, first to last
 * it is declared as a type*, pointing at each element in turn: read or change it as *it
 * followed by a statement or block, as for; break and continue work as usual
 * @warn arr is evaluated more than once, so it must have no side effects
 * @note an element appended in the loop is visited too
 */
#define dsa_array_for_each(type, it, arr) \
    for (type* it = (arr).at; it != (arr).at + (arr).size; ++it)

/**
 * the index of the first element of arr, a struct, @note not a pointer to one, equal to val, or arr.size if
 * there is none, as find in C++ returns end()
 *  if (dsa_array_find(arr, x) < arr.size) ...
 *  dsa_array_erase(arr, dsa_array_find(arr, x));     // erases the first x, if there is one
 * @warn val must be a variable, not a constant: the macro takes its address (int x = 30; not 30)
 * @note compares byte for byte: numbers and pointers; a struct only where it has no padding (RETROLIB's -zp1)
 * @warn arr is evaluated more than once, so it must have no side effects; val is evaluated once
 */
#define dsa_array_find(arr, val) \
    dsa_find_bytes((arr).at, (arr).size, sizeof(*(arr).at), &(val))

/**
 * copy the last element of arr, a struct, @note not a pointer to one, to *out and leave it in the array
 * true if copied, false if empty and *out is unchanged
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_array_back(arr, out) \
    ((arr).size == 0 ? false : (*(out) = (arr).at[(arr).size - 1], true))

/**
 * copy the last element of arr, a struct, @note not a pointer to one, to *out and remove it
 * true if removed, false if empty and *out is unchanged
 * @note with push_back, makes arr a stack
 * @warn arr is evaluated more than once, so it must have no side effects
 */
#define dsa_array_pop_back(arr, out) \
    ((arr).size == 0 ? false : (*(out) = (arr).at[--(arr).size], true))

/**
 * erase element i of arr, a struct, @note not a pointer to one, moving the elements after it down one: as erase in C++
 * true if erased, false if i is out of range
 * @note keeps the order, O(n): use dsa_array_erase_unordered when the order doesn't matter
 * @warn arr is evaluated more than once, so it must have no side effects; i is evaluated once
 * @warn in a for_each the element after the gap is skipped: loop down from size - 1 by index instead
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_array_erase(arr, i) \
    dsa_erase_bytes((arr).at, &(arr).size, sizeof(*(arr).at), (i))

/**
 * erase element i of arr, a struct, @note not a pointer to one, by moving the last element into its place
 * true if erased, false if i is out of range
 * @warn does not keep the order, O(1): the swap and pop of C++, erase_unsorted in EASTL
 * @warn arr is evaluated more than once, so it must have no side effects; i is evaluated once
 * @warn in a for_each the element moved into the gap is skipped: loop down from size - 1 by index instead
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_array_erase_unordered(arr, i) \
    dsa_erase_unordered_bytes((arr).at, &(arr).size, sizeof(*(arr).at), (i))

/**
 * empty arr, a struct, @note not a pointer to one, its storage is untouched
 * @warn an array of pointers: does not free what the elements point to
 */
#define dsa_array_clear(arr) ((arr).size = 0)

#endif
