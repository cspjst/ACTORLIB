# The mouse explained

> **This page is unfinished.** The parts marked *to come* describe the plan, and that code isn't written yet.

To you a mouse is one thing. To a program it is two, and ACTORLIB keeps them apart:

| | The cursor | The clicks |
|---|---|---|
| What is it? | a picture that follows your hand | news: a button went down, or came up |
| How often? | every frame | only when it happens |
| How does the program find out? | it asks the driver where the mouse is | it tells whoever wants to know |
| In ACTORLIB | an actor, with a mover | events |

There is no "the mouse moved" event. The mouse moves nearly all the time, so telling everyone about it would eat a slow machine alive. The cursor looks where the mouse is once a frame, and that is enough.

## From hand to screen

A mouse doesn't know where it is. All it can say is "I went a little to the left". The **mouse driver**, a small program such as `MOUSE.COM` loaded before yours, adds up all those little moves and keeps a position for you.

Your program asks the driver for it, through interrupt 33h. [MOUSELIB](https://github.com/cspjst/MOUSELIB) makes that a function call:

```c
mouse_position_and_button_status_t status;
mouse_get_position_and_button_status(&status);     // status.x, status.y and status.button
```

In CGA mode 6, 640 x 200, `x` runs from 0 to 639 and `y` from 0 to 199: one step for each pixel.

## Why we draw our own cursor

The driver can draw a cursor too. ACTORLIB leaves that one hidden and draws its own, for speed and freedom:

- **It is drawn with everything else,** at the same point in the frame, so the two never fight over the same pixels.
- **It is an actor.** It is painted, moved and freed like any other.
- **It can look how you like.**

## The simple cursor

[`actor_cursor_simple_t`](../src/ACTOR/actor_cursor_simple.h) is a cursor with one picture that never changes. Three things make it up, and they always belong together:

| | What it does |
|---|---|
| the **image** | the picture, in black and white |
| the **mask** | the picture's shape: which pixels belong to it, and which are background |
| the **hotspot** | the one pixel that does the pointing |

Here is the hand from `img/CURSORS.PBM`. `#` is black, `.` is white, a space is background, and `X` is the hotspot:

```
  ###
  #X#
 ##.###
#.#....#
#.#....#
 #.##..#
  #...#
   ###
```

Without the mask, the hand would arrive in a solid 8 x 8 box.

## The hotspot

A cursor covers dozens of pixels, but you can only point at one. For a hand it is the tip of the finger, and for a cross it is the centre. It is given as how far across and down it is from the top left of the picture: 3 and 1 for the hand.

The pictures and the hotspots are in two files, and a **cursor set** loads them together, so a cursor always gets the right hotspot:

```c
cursors = actor_cursor_set_load_pbm("..\\img\\CURSORS.PBM", "..\\img\\CURSORS.POS", CELL_HEIGHT);
cursor = actor_cursor_simple_new((actor_composite_t*)stage, cursors, 0);    // the first one, the hand
```

ACTORLIB's trick is that **the cursor's position is its hotspot**. Put the cursor at 100, 50 and the fingertip is at 100, 50. The picture is drawn up and to the left to make that true:

```c
gfx_point_t actor_cursor_simple_corner(const actor_cursor_simple_t* cursor) {
    gfx_point_t corner;
    corner.x = cursor->base.bounds.point.x - cursor->hotspot.x;
    corner.y = cursor->base.bounds.point.y - cursor->hotspot.y;
    return corner;
}
```

So the rest of your program can forget about hotspots. Where the cursor is, is where it points.

## Following the mouse

The cursor has no mouse code in it. A **mover** does that job. [`actor_mover_mouse_t`](../src/ACTOR/actor_mover_mouse.h) asks the driver where the mouse is once a frame, and moves its actor there. Give it to the cursor and the cursor follows the mouse:

```c
actor_mover_mouse_t mouse;
actor_mover_mouse_init(&mouse, NULL);
actor_set_mover(&cursor->base, &mouse.base);
```

From then on `actor_update` does the rest. The `NULL` is where a [constrainer](../src/ACTOR/actor_constrainer.h) can go, to keep the cursor inside part of the screen.

Reset the driver with `mouse_reset_get_installed_flag` after you set the graphics mode, so that it knows the size of the screen.

`src/DEMO/demo_mouse.c` is a whole program that does this.

## At the edges

The fingertip can point at any pixel, even one in a corner. The rest of the hand then hangs off the edge, and the cursor draws only the part that shows. Save what is under it in the same way, with `gfx_block_copy_bound` and `gfx_bound_hang`.

## Carrying something

To pick a card up, make it the cursor's child:

```c
actor_set_parent(card, (actor_composite_t*)cursor);
```

An actor's children move when it does, by the same amount. So the card stays held by whichever part you took hold of, and doesn't jump. The cursor is in the top layer, `ACTOR_Z_TOP`, so the hand is painted over what it carries.

To put the card down, give it another parent.

Deciding what to pick up, and where it may be dropped, is the job of a drag and drop manager, which is still to come.

## Clicks

The driver interrupts your program the moment a button goes down or comes up, and the news waits in a short queue. Once a frame, `actor_event_mouse_send` passes it on to your actors:

```c
actor_event_mouse_send(stage, &cursor->base);
```

Who gets it, and what they do about it, is in [Events explained](event-explainer.md).

## A cursor that changes

[`actor_cursor_stateful_t`](../src/ACTOR/actor_cursor_stateful.h) shows what is going on. It has three looks, and you choose a picture from the set for each:

| State | When | In `CURSORS.PBM` |
|---|---|---|
| released | no button is down | 0, the pointing hand |
| clicked | a button is down | 6, a fist |
| busy | your program says so | 7, an hourglass |

```c
hand = actor_cursor_stateful_new((actor_composite_t*)stage, cursors, 0, 6, 7);
```

The fist looks after itself. The cursor hears the same presses and releases as your other actors, from the mouse or from Space, and passes every one of them on. If you put an event handler on the stage itself, have it return `false` for presses and releases, or the cursor won't hear them.

Only you know when your program is busy, so say so, and draw a frame before you start. The hourglass shows at the next paint, and nothing is painted while you are working:

```c
actor_cursor_stateful_set_busy(hand, true);
// draw one frame here, then do the long job
actor_cursor_stateful_set_busy(hand, false);
```

Underneath, it is a simple cursor. A change of state only swaps the picture, the mask and the hotspot, so painting it costs no more. Wherever something wants a simple cursor, give it `&hand->base`.

Changing the look doesn't move where the cursor points, because its position is the hotspot, whichever picture is showing.

## Cursors that move by themselves (to come)

An hourglass that turns, say.
