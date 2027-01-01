# ELI5 - Inheritance in plain C

## Where the ideas come from

1. **Jeremy Thornton's own earlier work.** The actors and the stage began in earlier Java games code. The inheritance comes from [QUESTLIB](https://github.com/ifknot/QUESTLIB), a DOS text adventure library from 2025: its [`quest_composite.h`](https://github.com/ifknot/QUESTLIB/blob/main/src/QUEST/quest_composite.h) already puts the base struct first, and builds rooms, chests and items into a tree of parents and children. There, each object carries a tag saying what type it is.
2. **The ftable, suggested by Claude.** ACTORLIB replaces the tag with a pointer to a table of the type's functions, the ftable, explained below. It is simpler, and rather elegant: code no longer asks "what type are you?" and then decides what to do. It just calls the function in the table, and a new type needs no changes to the library.
3. **And others who got there first.** Neither trick is new, and these are good places to read more:
   - *Design Patterns*, 1994, by Gamma, Helm, Johnson and Vlissides, the "Gang of Four": the Composite pattern, a tree where one thing and a group of things are treated alike
   - C++ compilers, which build a table like this, the vtable, for every class with virtual functions
   - GTK's GObject: inheritance in C, base struct first, with a table of functions for each type
   - the Linux kernel's `file_operations`: a const table of function pointers, shared by every file of a kind
   - Qt's QObject: a parent that owns its children and deletes them

## The whole trick

C has no classes, but ACTORLIB has inheritance. A cursor *is an* actor. A card will be one too. Here is the whole trick, explained with pets.

It is two ideas, and neither is magic:

1. **Put the parent's struct first.** Then a pointer to the child is also a pointer to the parent.
2. **Carry a calling card of functions.** Each object points to a table of the functions to call for its own type.

The code below is all in [`src/DEMO/demo_pets.c`](../src/DEMO/demo_pets.c), and it runs.

## Idea 1: dolls inside dolls

Think of Russian dolls, all lined up by their heads. A puppy has a pet inside it, and the pet has an actor inside it:

```
puppy_t   +--------------------------------+-------+
          | pet_t                          | woofs |
          | +---------------------+------+ |       |
          | | actor_t: bounds ... | name | |       |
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

## Idea 2: a calling card of functions

ACTORLIB has never heard of your pet. So how can it paint one?

Every object carries a calling card: a table of its type's functions, one to clean up, one to paint, one to update. To paint any actor, ACTORLIB looks up the paint function in that actor's table and calls it. It never needs to know what type the actor is.

In C, the table is a struct of function pointers, called the **ftable**, short for function table. First write the functions:

```c
static void pet_paint(actor_t* actor) {
    pet_t* pet = (pet_t*)actor;
    printf("%s is at %u, %u\n", pet->name, actor->bounds.point.x, actor->bounds.point.y);
    printf("  pet woof!\n");
}

static void pet_deinit(actor_component_t* component) {
    pet_t* pet = (pet_t*)component;
    printf("%s goes home\n", pet->name);
    actor_deinit((actor_t*)component);
}
```

Then put them in the table:

```c
static const actor_ftable_t PET_FTABLE = {
    { pet_deinit },         // deinit: a pet's own
    pet_paint,              // paint: a pet's own
    actor_base_update       // update: inherited from actor
};
```

Piece by piece:

| Piece | What it means |
|---|---|
| `static` | private to this file |
| `const` | the table never changes |
| `actor_ftable_t` | the type of the table: a slot each for deinit, paint and update |
| `PET_FTABLE` | this table's name. There is one for each *type*, shared by every pet; each object only holds a pointer to it |
| `{ pet_deinit }` | the function that cleans up a pet |
| `pet_paint` | the function that paints a pet. There are no brackets after it: `pet_paint` is a pointer to the function, `pet_paint(actor)` would call it |
| `actor_base_update` | a pet does nothing special each frame, so it uses the plain actor's function. **That is how you inherit a function: put your parent's in your table** |

The order matters, because C fills the slots by position.

Why does `pet_deinit` have braces of its own? It's the dolls again. The actor's table has a smaller table inside it, and that comes first:

```c
typedef struct {
    actor_component_ftable_t base;                      // { deinit }, called when the actor is freed
    void (*paint)(actor_t* actor);                      // called by actor_paint, if visible
    void (*update)(actor_t* actor, uint16_t tick);      // called by actor_update
} actor_ftable_t;
```

The smaller table holds only `deinit`. The code that looks after parents and children uses just that part, so it can clean up any object without knowing that painting exists. The tables inherit the same way the structs do: base first.

Two things to notice in the functions:
- **They are handed a pointer to a parent type, and turn it back into a `pet_t*`.** That is safe here, because only pets, and types made from pet, use this function.
- **`pet_deinit` finishes by calling the parent's version,** `actor_deinit`. In C++ or Java you would say "call super". Do your own bit, then let your parent do theirs. `pet_paint` doesn't need to, because a plain actor has no picture.

## Making one

Two functions. `_init` fills in an object, and `_new` gets the memory for one first:

```c
static void pet_init(pet_t* pet, const actor_ftable_t* ftable, const char* name) {
    if (!ftable) ftable = &PET_FTABLE;      // no table given: this is an ordinary pet, so use a pet's
    actor_init(&pet->base, ftable);         // the parent sets up its part first, and keeps the table
    pet->name = name;                       // then the pet sets up what it adds
}

static pet_t* pet_new(actor_composite_t* parent, const char* name) {
    pet_t* pet = malloc(sizeof(*pet));
    if (!pet) return NULL;
    pet_init(pet, NULL, name);
    actor_set_parent((actor_t*)pet, parent);
    return pet;
}
```

- `pet_init` fills in the actor part by calling `actor_init`, then adds its own.
- It takes an `ftable` so that a *child* of pet can pass its own table. `NULL` means "I'm an ordinary pet".
- `actor_set_parent` gives the pet to its parent, which will free it.

You could use a cheeky ternary op like this if you wish, in place of the first two lines of `pet_init`:

```c
actor_init(&pet->base, ftable ? ftable : &PET_FTABLE);     // the table given, or a pet's if there is none
```

ACTORLIB's own `_init` functions do it this way.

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

static const actor_ftable_t PUPPY_FTABLE = { { pet_deinit }, puppy_paint, actor_base_update };

static puppy_t* puppy_new(actor_composite_t* parent, const char* name, uint16_t woofs) {
    puppy_t* puppy = malloc(sizeof(*puppy));
    if (!puppy) return NULL;
    pet_init(&puppy->base, &PUPPY_FTABLE, name);
    puppy->woofs = woofs;
    actor_set_parent((actor_t*)puppy, parent);
    return puppy;
}
```

Look at its table: `pet_deinit` is a pet's function, `puppy_paint` is its own, and `actor_base_update` is an actor's. Three generations in one table.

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

`demo_pets` paints only the garden, and frees only the garden. For each child, the library looked in the child's table and called what it found: a pet's functions for Rex, a puppy's for Pip. Pip gives a pet woof first, because `puppy_paint` calls `pet_paint`, then adds its own two. The library did that without knowing that pets exist.

To run it, call `demo_pets();` from `src/main.c`, as in [Getting started](getting-started.md#your-first-actor).

## A real one: the cursor that clenches

Pets that woof are a toy. Here is the same trick doing a proper job.

ACTORLIB's mouse cursor is a pointing hand. It becomes a fist while you hold a button down, and an hourglass while the program is busy. It is the third doll in a set:

| Doll | What it adds |
|---|---|
| `actor_t` | a place on the screen, children, a mover |
| [`actor_cursor_simple_t`](../src/ACTOR/actor_cursor_simple.h) | one picture, its mask and its hotspot, and how to paint them |
| [`actor_cursor_stateful_t`](../src/ACTOR/actor_cursor_stateful.h) | three looks, and which one to wear |

```c
typedef struct {
    actor_cursor_simple_t base;     // its cursor, mask and hotspot are those of the look showing now
    actor_cursor_look_t looks[ACTOR_CURSOR_STATES];
    uint16_t        state;          // ACTOR_CURSOR_*: read it, but don't write it
    uint16_t        down;           // a bit for each button that is down: 1 << ACTOR_BUTTON_*
    bool            busy;
} actor_cursor_stateful_t;
```

Its table tells the whole story. Each line comes from a different generation:

```c
static const actor_ftable_t ACTOR_CURSOR_STATEFUL_FTABLE = {
    { cursor_deinit },
    actor_cursor_simple_paint,
    actor_base_update
};
```

- **deinit is its own,** as it owns more than its parent does: three looks, not one.
- **paint is its parent's.** It has no paint function at all.
- **update is its grandparent's.** It moves like any other actor.

How can it look different, if it paints just as its parent does? It changes what its parent is holding:

```c
static void show(actor_cursor_stateful_t* cursor, uint16_t state) {
    const actor_cursor_look_t* look = &cursor->looks[state];
    cursor->base.cursor = look->cursor;
    cursor->base.mask = look->mask;
    cursor->base.hotspot = look->hotspot;
    cursor->state = state;
}
```

The simple cursor paints whatever picture it has, and never finds out that somebody keeps swapping it. So the clever cursor costs no more to paint than the simple one. There is no "which look am I wearing?" in every frame, only a swap when something changes.

**One trap.** The picture showing now has two pointers to it: one in `looks`, and one in the parent. Free it through both and your program is in trouble. So its deinit frees the looks, sets the parent's pointers to `NULL`, and only then calls the parent's deinit. When a child lends its parent something, the child must take it back.

How does it know that a button is down? That is the other half of the story: see [Events explained](event-explainer.md#a-real-one-the-cursor-that-clenches).

## If you know C++

| C++ | Here |
|---|---|
| `class pet : public actor` | `typedef struct { actor_t base; ... } pet_t;` |
| virtual function | a function pointer in the ftable |
| vtable | the ftable, `PET_FTABLE` |
| the hidden vtable pointer | `ftable`, not hidden, set by `_init` |
| `override` | put your function in your table |
| `pet::paint()` | `pet_paint(actor)`, as in `puppy_paint` |
| constructor, `new` | `pet_init`, `pet_new` |
| virtual destructor, `delete` | `pet_deinit`, `actor_free` |

C++ writes all this for you. Here you can see every piece, and what each one costs: one pointer in each object, and an indirect call for each virtual function.

## Rules to keep

1. **`base` goes first.** Put anything before it and every cast is wrong. The compiler won't tell you.
2. **Call through the table.** Use `actor_paint(actor)`, never `pet_paint(actor)`, unless you are a child calling your parent's.
3. **Call the parent's version too, always in deinit.** Forget it there and your children are never freed. In paint, call it if you want the parent's picture as well as yours. Don't paint your children: `actor_paint` does that, each in its layer.
4. **Free with `actor_free`, never `free`.** Only `actor_free` calls the type's deinit.
5. **Casting up is always safe; casting down is a promise.** A puppy is always an actor. An actor is only a puppy if you know it is.

## To make your own type

1. A struct with its parent's struct first, named `base`.
2. The functions you want to change, calling the parent's version where you need it.
3. A `static const actor_ftable_t` table: yours where you changed something, the parent's where you didn't.
4. `_init`: call the parent's init with your table, then set your own members.
5. `_new`: `malloc`, `_init`, then `actor_set_parent`.

For a real one that draws, read [`actor_cursor_simple.c`](../src/ACTOR/actor_cursor_simple.c). It is these five steps and little else. For one that builds on that, read [`actor_cursor_stateful.c`](../src/ACTOR/actor_cursor_stateful.c).
