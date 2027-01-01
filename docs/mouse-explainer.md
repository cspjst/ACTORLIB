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

ACTORLIB's trick is that **the cursor's position is its hotspot**. Put the cursor at 100, 50 and the fingertip is at 100, 50. The picture is drawn up and to the left to make that true:

```c
uint32_t actor_cursor_simple_corner(const actor_cursor_simple_t* cursor) {
    return GFX_POINT(cursor->base.pos.x - cursor->hotspot.x, cursor->base.pos.y - cursor->hotspot.y);
}
```

So the rest of your program can forget about hotspots. Where the cursor is, is where it points.

## Following the mouse (to come)

The cursor has no mouse code in it. A **mover** will do that job: once a frame it asks the driver where the mouse is, and moves its actor there. Give it to the cursor and the cursor follows the mouse. Give it to a playing card and the card does.

## Carrying something (to come)

Pick up a card by its corner and it should stay held by its corner. Move it straight to the mouse's position and it jumps instead. The cure is to remember where you took hold of it.

## Clicks (to come)

Button down and button up, and who gets told.

## Cursors that change (to come)

An arrow that becomes a hand, or an hourglass that turns. Each picture will have its own mask and its own hotspot. Changing from one to another won't make the cursor jump, because its position is the hotspot, whichever picture is showing.
