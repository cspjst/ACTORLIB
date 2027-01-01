# Getting started

Run the demo, build it yourself, then put your first actor on the screen.

ACTORLIB draws actors on a CGA screen in mode 6, 640 x 200, black and white. This page assumes you know C and your way round DOS.

## Run it first

`bin/TEST.EXE` is already built. It needs a CGA machine, or DOSBox-X with `machine=cga` in its config. Run it from `bin`, because it loads its art from `..\img`:

```
mount c /path/to/ACTORLIB
c:
cd bin
TEST
```

It prepares its art, then times how fast it can move actors, which takes a while on an XT. Then press Enter at each prompt to see the cursors, set them moving, stop them, and leave.

## Build it

You need:
- [Open Watcom v2](https://github.com/open-watcom/open-watcom-v2), with `WATCOM` and `INCLUDE` set and its tools on your `PATH`
- [CMake](https://cmake.org) 3.10 or later
- a bash shell, for the two scripts

The other RETROLIB libraries ACTORLIB uses are included, so there is nothing else to fetch.

```bash
git clone https://github.com/cspjst/ACTORLIB.git
cd ACTORLIB/src
./cmk.sh        # configure; run it again whenever you add a .c file
./bld.sh        # build ../bin/TEST.exe
```

ACTORLIB has no released `ACTOR.lib` yet, so for now write your program inside this repo, as the demos are.

## Your first actor

One cursor, circling the centre of the screen until you press a key. The whole program is [`src/DEMO/demo_first.c`](../src/DEMO/demo_first.c). To run it, edit `src/main.c`: add `#include "DEMO/demo_first.h"`, and call `demo_first();` in place of `demo_cursors();`. Then build.

It has five steps.

### 1. Load the art

```c
// 1. the art
cursors = actor_cursor_set_load_pbm("..\\img\\CURSORS.PBM", "..\\img\\CURSORS.POS", CELL_HEIGHT);
if (!cursors) return;
```

- A cursor set is two files. The art is a PBM file (binary, `P4`). `CURSORS.PBM` is a strip of cells, one above the other, 16 x 8 pixels each: a cursor's image, then its mask, then the next cursor's image, and so on.
- `CURSORS.POS` is a text file with each cursor's hotspot, one to a line. The hotspot is the point in the cell that does the selecting, such as the tip of a finger.
- Loading also gets the art ready for fast drawing. It turns PBM's black-is-1 into CGA's white-is-1, and makes seven more copies, each shifted one more pixel to the right. Drawing at any x then only has to pick a copy.
- That is why the cells are 16 wide for an 8 pixel cursor: the spare 8 pixels give it room to shift.
- If the two files don't match, say five cursors but four hotspots, loading fails and tells you.

### 2. Make the actors

```c
// 2. the actors
stage = actor_new(NULL);
if (!stage) { actor_cursor_set_free(cursors); return; }
cursor = actor_cursor_simple_new((actor_composite_t*)stage, cursors, 0);
if (!cursor) { actor_free(stage); actor_cursor_set_free(cursors); return; }
```

- `stage` is a plain actor. It draws nothing itself; it is there to hold others.
- `cursor` is given `stage` as its parent. **A parent owns its children**, so freeing the stage frees the cursor too.
- The `0` picks the first cursor in the set, with its image, mask and hotspot. Move the cursor to 100, 50 and its hotspot lands there.

### 3. Make it move

```c
// 3. the movement
actor_move_to(stage, GFX_SCREEN_WIDTH / 2, GFX_SCREEN_HEIGHT / 2);
actor_orbit_init(&orbit, 60, 2);
actor_set_mover(stage, &orbit.base);
```

- A **mover** moves an actor, or its children, once a frame. `actor_orbit_t` turns an actor's children round it, so it goes on the stage, not on the cursor.
- 60 is the radius in pixels. 2 is the angle to turn each frame, with 256 to the full circle, so once round takes 128 frames.
- The actor only borrows its mover. Keep the mover for as long as the actor uses it.

It looks like a tall ellipse, because mode 6 pixels are taller than they are wide.

### 4. Run the frames

```c
// 4. the frame loop
old_mode = gfx_enter();
gfx_fill_rows(0xFFFF, 0xFFFF);
actor_update(stage, tick);
at = actor_cursor_simple_corner(cursor);
gfx_block_copy(under, at.u, CELL_WIDTH, CELL_HEIGHT);
while (!kbhit()) {
    actor_update(stage, tick++);
    gfx_sync();
    gfx_block_paste(under, at.u, CELL_WIDTH, CELL_HEIGHT);
    at = actor_cursor_simple_corner(cursor);
    gfx_block_copy(under, at.u, CELL_WIDTH, CELL_HEIGHT);
    actor_paint(stage);
}
getch();
gfx_leave(old_mode);
```

Each frame:
1. `actor_update` works out the new positions, from a count of the frames. It draws nothing.
2. `gfx_sync` waits for the vertical retrace, so the drawing isn't seen half done.
3. The background that was under the cursor is put back, which rubs the cursor out.
4. The background at its new place is saved, ready for the next frame.
5. `actor_paint` draws the stage and everything on it.

Two things to remember:
- **You look after the background.** ACTORLIB doesn't save it for you yet. With several actors, put all the backgrounds back, then save all the new ones, and only then paint. [`demo_cursors.c`](../src/DEMO/demo_cursors.c) does this for five.
- **Nothing is clipped.** Keep every actor wholly on the screen.

### 5. Tidy up

```c
// 5. tidy up
actor_free(stage);
actor_cursor_set_free(cursors);
```

Free the actors before the set, because the cursor is still using the set's art.

## Things to try

- Change the `0` in `actor_cursor_simple_new` to 1, 2, 3 or 4 for the other cursors.
- Add a second cursor to the same stage. The orbit spaces its children evenly, so the two sit opposite each other. It needs its own `under` and `at`.
- Move the stage a little each frame with `actor_move_by`, and the circle goes with it.

## If it goes wrong

| What you see | Why |
|---|---|
| It returns at once with an error about the file | You aren't in `bin`, so `..\img\CURSORS.PBM` isn't found |
| The screen stays as text, or is garbled | The machine isn't CGA. In DOSBox-X, set `machine=cga` |
| Undefined symbols after adding a `.c` file | Run `./cmk.sh` again, then `./bld.sh` |
| The cursor flickers or tears in DOSBox-X | In mode 6 it signals the retrace twice a frame, which upsets `gfx_sync`. `gfx_sync_area`, used in `demo_cursors.c`, copes with it |

## Where next

- [Inheritance in plain C](inheritance-explainer.md): how a cursor can be an actor, and how to make your own type
- [`src/ACTOR/actor.h`](../src/ACTOR/actor.h): the actor, painting, updating, movers, and how to make your own type
- [`src/ACTOR/actor_composite.h`](../src/ACTOR/actor_composite.h): parents and children
- [`src/GFX/gfx.h`](../src/GFX/gfx.h): every graphics call, in one list
- [How the pieces fit together](../README.md#design)
