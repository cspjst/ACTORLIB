/**
 * The example in docs/inheritance-explainer.md: keep the two the same. Written by Claude.
 */
#include <stdio.h>
#include <stdlib.h>

#include "demo_pets.h"
#include "../ACTOR/actor.h"

// ---- a pet is an actor ----

typedef struct {
    actor_t base;           // the actor part, always first
    const char* name;       // what a pet adds
} pet_t;

static void pet_paint(actor_t* actor) {
    pet_t* pet = (pet_t*)actor;
    printf("%s is at %u, %u\n", pet->name, actor->pos.x, actor->pos.y);
    printf("  pet woof!\n");
    actor_base_paint(actor);
}

static void pet_deinit(actor_component_t* component) {
    pet_t* pet = (pet_t*)component;
    printf("%s goes home\n", pet->name);
    actor_deinit((actor_t*)component);
}

static const actor_ftable_t PET_FTABLE = {
    { pet_deinit },         // deinit: a pet's own
    pet_paint,              // paint: a pet's own
    actor_base_update       // update: inherited from actor
};

static void pet_init(pet_t* pet, const actor_ftable_t* ftable, const char* name) {
    if (!ftable) ftable = &PET_FTABLE;      // no table given: this is an ordinary pet, so use a pet's
    actor_init(&pet->base, ftable);         // the parent sets up its part first, and keeps the table
    pet->name = name;                       // then the pet sets up what it adds
}

static pet_t* pet_new(actor_composite_t* parent, const char* name) {
    pet_t* pet = malloc(sizeof(*pet));
    if (!pet) return NULL;
    pet_init(pet, NULL, name);
    actor_component_set_parent((actor_component_t*)pet, parent);
    return pet;
}

// ---- a puppy is a pet ----

typedef struct {
    pet_t base;             // the pet part, always first
    uint16_t woofs;         // what a puppy adds
} puppy_t;

static void puppy_paint(actor_t* actor) {
    puppy_t* puppy = (puppy_t*)actor;
    pet_paint(actor);
    for (uint16_t i = 0; i < puppy->woofs; ++i) printf("  puppy woof!\n");
}

static const actor_ftable_t PUPPY_FTABLE = { { pet_deinit }, puppy_paint, actor_base_update };

static puppy_t* puppy_new(actor_composite_t* parent, const char* name, uint16_t woofs) {
    puppy_t* puppy = malloc(sizeof(*puppy));
    if (!puppy) return NULL;
    pet_init(&puppy->base, &PUPPY_FTABLE, name);
    puppy->woofs = woofs;
    actor_component_set_parent((actor_component_t*)puppy, parent);
    return puppy;
}

// ---- and the payoff ----

void demo_pets() {
    actor_t* garden = actor_new(NULL);
    if (!garden) return;
    pet_t* rex = pet_new((actor_composite_t*)garden, "Rex");
    puppy_t* pip = puppy_new((actor_composite_t*)garden, "Pip", 2);
    if (rex && pip) {
        actor_move_to((actor_t*)rex, 10, 20);
        actor_move_to((actor_t*)pip, 30, 40);
        actor_paint(garden);
    }
    actor_free(garden);
}
