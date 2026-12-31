/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 *
 * the element-type-free helpers behind the arrays' _find, _erase and _erase_unordered, header only
 * the array macros pass each one the elements, their count and sizeof one element, so the helper needs no type
 * and the macro argument it returns from is evaluated once, so a call can be passed straight to another
 * @note call them through the array macros, not directly
 */
#ifndef DSA_BYTES_H
#define DSA_BYTES_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

/**
 * the index of the first of size elements of width bytes from at that matches *val byte for byte, or size if none
 */
static inline size_t dsa_find_bytes(const void* at, size_t size, size_t width, const void* val) {
    const char* p = (const char*)at;
    size_t i = 0;
    while (i < size && memcmp(p + i * width, val, width) != 0) ++i;
    return i;
}

/**
 * erase element i of the *size elements of width bytes from at, moving the elements after it down one
 * true if erased, false if i is out of range (i == *size, find's not found, included)
 */
static inline bool dsa_erase_bytes(void* at, size_t* size, size_t width, size_t i) {
    char* p = (char*)at;
    if (i >= *size) return false;
    --*size;
    memmove(p + i * width, p + (i + 1) * width, (*size - i) * width);
    return true;
}

/**
 * erase element i of the *size elements of width bytes from at, moving the last element into its place
 * true if erased, false if i is out of range (i == *size, find's not found, included)
 */
static inline bool dsa_erase_unordered_bytes(void* at, size_t* size, size_t width, size_t i) {
    char* p = (char*)at;
    if (i >= *size) return false;
    --*size;
    if (i != *size) memcpy(p + i * width, p + *size * width, width);   // the last into the gap, unless it was the last
    return true;
}

#endif
