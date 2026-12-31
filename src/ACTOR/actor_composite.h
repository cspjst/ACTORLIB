/**
 * Provides a parent-child relationship management system for game entities
 */
#ifndef ACTOR_COMPOSITE_H
#define ACTOR_COMPOSITE_H

#include "../include/DSA/dsa_dynamic_array.h"

typedef struct actor_component_t actor_component_t;

typedef struct actor_component_t {
    actor_component_t* parent;

} actor_component_t;

typedef struct {
    actor_component_t**  at;
    size_t  size;
    size_t  capacity;
} actor_component_array_t;


typedef struct {
    actor_component_t base;

} actor_composite_t;

#endif
