# ELI5 - Inheritance in plain C

C has no classes, but ACTORLIB has inheritance. A cursor *is an* actor. A card will be one too. Here is the whole trick, explained with pets.

It is two ideas, and neither is magic:

1. **Put the parent's struct first.** Then a pointer to the child is also a pointer to the parent.
2. **Carry a list of phone numbers.** Each object knows which functions to call for its own type.

The code below is all in [`src/DEMO/demo_pets.c`](../src/DEMO/demo_pets.c), and it runs.

## Idea 1: dolls inside dolls

Think of Russian dolls, all lined up by their heads. A puppy has a pet inside it, and the pet has an actor inside it:

```
puppy_t   +--------------------------------+-------+
          | pet_t                          | woofs |
          | +---------------------+------+ |       |
          | | actor_t: pos, z ... | name | |       |
          | +---------------------+------+ |       |
          +--------------------------------+-------+
          ^
          all three start at the same address
```

In C that is just a struct whose first member is another struct:

```c
typedef struct {
    actor_t base;           // the actor part, always first
    const char* name;       // what a pet adds
} pet_t;
```

Because `base` comes first, the address of a pet *is* the address of its actor. So this is safe, and costs nothing:

```c
actor_t* actor = (actor_t*)pet;     // "I only care that it's an actor"
```

Anything that works on an actor now works on a pet: `actor_move_to`, `actor_set_mover`, being a child of another actor, all of it. You wrote none of that.

## Idea 2: a list of phone numbers

ACTORLIB has never heard of your pet. So how can it paint one?

Every object carries a card of phone numbers: who to ring to clean up, who to ring to paint, who to ring to update. ACTORLIB doesn't know who will answer. It just rings the number on the card.

In C, a phone number is a function pointer, and the card is a struct of them, called the **ops table**. First write the functions:

```c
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
```

Then the card, with the numbers in this order: clean up, paint, update.

```c
static const actor_ops_t PET_OPS = { { pet_deinit }, pet_paint, actor_base_update };
```

A pet has nothing special to do each frame, so for update it gives the ordinary actor's number, `actor_base_update`. That is how you inherit a function: put your parent's on your card.

There is one card for each *type*, shared by every pet, and each object only holds a pointer to it.

Two things to notice in the functions:
- **They are handed an `actor_t*`, and turn it back into a `pet_t*`.** That is safe here, because only pets carry this card.
- **They finish by calling the parent's version,** `actor_base_paint` and `actor_deinit`. In C++ or Java you would say "call super". Do your own bit, then let your parent do theirs.

## Making one

Two functions. `_init` fills in an object, and `_new` gets the memory for one first:

```c
static void pet_init(pet_t* pet, const actor_ops_t* ops, const char* name) {
    actor_init(&pet->base, ops ? ops : &PET_OPS);
    pet->name = name;
}

static pet_t* pet_new(actor_composite_t* parent, const char* name) {
    pet_t* pet = malloc(sizeof(*pet));
    if (!pet) return NULL;
    pet_init(pet, NULL, name);
    actor_component_set_parent((actor_component_t*)pet, parent);
    return pet;
}
```

- `pet_init` fills in the actor part by calling `actor_init`, then adds its own.
- It takes an `ops` so that a *child* of pet can pass its own card. `NULL` means "I'm an ordinary pet".
- `actor_component_set_parent` gives the pet to its parent, which will free it.

## Again, one doll bigger

A puppy is a pet with more woof. It changes one thing, painting, and inherits the rest:

```c
typedef struct {
    pet_t base;             // the pet part, always first
    uint16_t woofs;         // what a puppy adds
} puppy_t;

static void puppy_paint(actor_t* actor) {
    puppy_t* puppy = (puppy_t*)actor;
    pet_paint(actor);
    for (uint16_t i = 0; i < puppy->woofs; ++i) printf("  puppy woof!\n");
}

static const actor_ops_t PUPPY_OPS = { { pet_deinit }, puppy_paint, actor_base_update };

static puppy_t* puppy_new(actor_composite_t* parent, const char* name, uint16_t woofs) {
    puppy_t* puppy = malloc(sizeof(*puppy));
    if (!puppy) return NULL;
    pet_init(&puppy->base, &PUPPY_OPS, name);
    puppy->woofs = woofs;
    actor_component_set_parent((actor_component_t*)puppy, parent);
    return puppy;
}
```

Look at the card: `pet_deinit` is a pet's number, `puppy_paint` is its own, and `actor_base_update` is an actor's. Three generations on one card.

## The payoff

```c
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
```

It prints:

```
Rex is at 10, 20
  pet woof!
Pip is at 30, 40
  pet woof!
  puppy woof!
  puppy woof!
Pip goes home
Rex goes home
```

`demo_pets` paints only the garden, and frees only the garden. The garden rang each child's number, Rex answered as a pet and Pip as a puppy, and both were cleaned up. Pip gives a pet woof first, because `puppy_paint` calls `pet_paint`, then adds its own two. The library did that without knowing that pets exist.

To run it, call `demo_pets();` from `src/main.c`, as in [Getting started](getting-started.md#your-first-actor).

## If you know C++

| C++ | Here |
|---|---|
| `class pet : public actor` | `typedef struct { actor_t base; ... } pet_t;` |
| virtual function | a function pointer in the ops table |
| vtable | the ops table, `PET_OPS` |
| the hidden vtable pointer | `ops`, not hidden, set by `_init` |
| `override` | put your function in your table |
| `actor::paint()` | `actor_base_paint(actor)` |
| constructor, `new` | `pet_init`, `pet_new` |
| virtual destructor, `delete` | `pet_deinit`, `actor_free` |

C++ writes all this for you. Here you can see every piece, and what each one costs: one pointer in each object, and an indirect call for each virtual function.

## Rules to keep

1. **`base` goes first.** Put anything before it and every cast is wrong. The compiler won't tell you.
2. **Call through the card.** Use `actor_paint(actor)`, never `pet_paint(actor)`, unless you are a child calling your parent's.
3. **Call the parent's version too.** Forget it in paint and your children don't show. Forget it in deinit and they are never freed.
4. **Free with `actor_free`, never `free`.** Only `actor_free` rings the clean-up number.
5. **Casting up is always safe; casting down is a promise.** A puppy is always an actor. An actor is only a puppy if you know it is.

## To make your own type

1. A struct with its parent's struct first, named `base`.
2. The functions you want to change, each calling the parent's version.
3. A `static const actor_ops_t` table: yours where you changed something, the parent's where you didn't.
4. `_init`: call the parent's init with your table, then set your own members.
5. `_new`: `malloc`, `_init`, then `actor_component_set_parent`.

For a real one that draws, read [`actor_cursor.c`](../src/ACTOR/actor_cursor.c). It is these five steps and little else.
