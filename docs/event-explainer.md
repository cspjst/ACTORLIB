# Events explained

> **This page is a draft.** The parts marked *to come* describe the plan, and that code isn't written yet.

Your cards are on the table, and the hand follows the mouse. Now somebody clicks. Which card did they mean, and what should it do?

If you have written a game before, you may have answered with something like this:

```c
if (clicked) {
    if (x >= ace_x && x < ace_x + 40 && y >= ace_y && y < ace_y + 40) turn_over_ace();
    else if (x >= king_x && x < king_x + 40 && ...
```

It works for two cards. Then there are 52, they overlap, they move about, there is a button that says Deal, and the whole lot has to be ignored while the game is paused.

With events you don't write that list. You say what *one* card does when it is clicked, and ACTORLIB finds the card.

## An event is a note

An event is a small note that says what happened:

| On the note | For example |
|---|---|
| `type` | a button was pressed |
| `button` | the left one |
| `pos` | at 105, 60 |

It doesn't say "mouse" anywhere. That is on purpose. If Space sends the same note as the left button, your game can be played on a machine with no mouse, and not one card has to know.

## Pass it on

Your actors are a tree: the table holds the cards. You hand the note to the table, and it is passed down, like this:

1. **Is it yours?** The actor looks at the note. If it is, it deals with it and keeps it, and that is the end.
2. **If not, pass it on.** Its children are asked, one at a time, **the top one first**.

Say the King lies half over the Ace, and the click is where they overlap:

```
click at 125, 60
    table    not mine, pass it on
    King     that's me!                 and the Ace never hears of it
```

The top card is asked first because it is the one you can see. That is the card the player meant.

An actor that isn't visible isn't asked, since nobody can click on what they can't see. Its children still are.

## What a card does

An actor is told what to do by an **event handler**. It is the twin of the mover: a mover says how an actor moves, and a handler says what it does when something happens.

A handler is a struct with one function in it. The function answers the question "is it yours?" with `true` or `false`:

```c
static bool card_handle(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    card_t* card = (card_t*)actor;
    (void)handler;
    switch (event->type) {
    case ACTOR_EVENT_PRESS:
        if (!is_on_card(actor, event->pos)) return false;       // not me: try the next one
        printf("  %s: that's me!\n", card->name);
        return true;                                            // mine: stop here
```

The card works out for itself whether the click was on it:

```c
static bool is_on_card(const actor_t* card, gfx_point_t pos) {
    return (uint16_t)(pos.x - card->bounds.point.x) < card->bounds.dim.w      // how far across the card?
        && (uint16_t)(pos.y - card->bounds.point.y) < card->bounds.dim.h;     // and how far down?
}
```

An actor has a rectangle, its `bounds`. `bounds.point` is the top left corner, which is the actor's position, so the rectangle goes wherever the actor goes. `bounds.dim` is the size. That starts at nothing, so tell each card how big it is when you make it:

```c
    card->base.bounds.dim.w = CARD_WIDTH;
    card->base.bounds.dim.h = CARD_HEIGHT;
```

Where are the other two comparisons, for a click to the left of the card or above it? They aren't needed. The numbers are unsigned, so 5 pixels to the left isn't -5 but 65531, and that is far too big to be on the card. It works for a card hanging off the left of the screen too.

So that is the `if` from the top of the page, but shorter, written once, and right for every card wherever it has moved to.

Now make the handler, and give it to the cards. They can all share one:

```c
static const actor_event_handler_t CARD_HANDLER = { card_handle };

actor_set_event_handler(&ace->base, &CARD_HANDLER);
actor_set_event_handler(&king->base, &CARD_HANDLER);
```

`card_t` is an actor with a name added. If that `(card_t*)actor` looks odd, read [Inheritance in plain C](inheritance-explainer.md) first.

## Send one

Fill in the note and hand it to the table:

```c
static void click(actor_t* root, uint16_t x, uint16_t y) {
    actor_event_t event = { ACTOR_EVENT_PRESS, ACTOR_BUTTON_LEFT };
    event.pos.x = x;
    event.pos.y = y;
    printf("click at %u, %u\n", x, y);
    if (!actor_send_event(root, &event)) printf("  nobody wanted it\n");
}
```

`actor_send_event` returns `true` if somebody took it. With the Ace at 100, 50 and the King at 120, 50:

```
click at 105, 60
  Ace: that's me!
click at 125, 60
  King: that's me!
click at 300, 60
  nobody wanted it
```

## Things you may want to do

### Use a real mouse

Start listening once, after you have set the graphics mode and reset the driver:

```c
if (has_mouse) actor_event_mouse_install();
```

Then, once a frame, before `actor_update`:

```c
actor_event_mouse_send(table, &cursor->base);
```

That sends a press or a release each time a button has gone down or come up, in the order it happened. `pos` is where the cursor is pointing, since that is what the player was looking at.

And when you have finished:

```c
actor_event_mouse_remove();
```

**How it works.** The driver interrupts your program the moment a button changes. That is no time to go turning cards over: you may be halfway through drawing one. So all the interrupt does is drop a note in a **ring buffer**, a short queue, and get out of the way. Your program reads the notes when it is ready, once a frame. However quick the click, its note is waiting.

### Let Space click too

Tell it which key does the work of which button:

```c
actor_event_key_t space;
actor_event_key_init(&space, SCAN_SPACE, ACTOR_BUTTON_LEFT);
```

and then, once a frame:

```c
actor_event_key_send(&space, table, &cursor->base);
```

Your cards get the same press and release as from the left button, and can't tell the difference. Holding Space down is one press, not a stream of them. It needs the [keyboard handler](keyboard-explainer.md#listening-in) to be installed.

The cursor never gets in the way, even though it is on top of everything. A simple cursor has no event handler, and the one that changes its look [passes everything on](#a-real-one-the-cursor-that-clenches).

### Pause the game

Give the table a handler that keeps every note. Nothing below it hears a thing, and you haven't touched a single card:

```c
static bool paused_handle(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    (void)handler;
    (void)actor;
    (void)event;
    printf("  the game is paused\n");
    return true;
}
```

To carry on, take it away again:

```c
actor_set_event_handler(table, NULL);
```

### Make up your own events

An event needn't be a click. Number your own from `ACTOR_EVENT_USER`:

```c
#define EVENT_DEAL  ACTOR_EVENT_USER        // an event of the game's own
```

```c
static const actor_event_t DEAL = { EVENT_DEAL };
actor_send_event(table, &DEAL);
```

### Tell everybody

This time every card should hear, not only the first. So each does its part and then answers `false`, and the note goes on to the next:

```c
    case EVENT_DEAL:
        printf("  %s: here I come\n", card->name);
        return false;                                           // heard it, and so can the others
```

```
deal
  King: here I come
  Ace: here I come
```

The King is first because he is on top.

### Pick a card up

Make it the cursor's child, as in [Carrying something](mouse-explainer.md#carrying-something), and return `true`. The cursor is in the top layer, so from then on the card in the hand is the first to be asked, and it is the first to hear when the button is let go.

## A real one: the cursor that clenches

Cards that say "that's me!" are a toy. Here is a handler doing a proper job.

ACTORLIB's [`actor_cursor_stateful_t`](../src/ACTOR/actor_cursor_stateful.h) is a pointing hand that becomes a fist while a button is down. Nobody tells it to. It hears the same notes as the cards do:

```c
// hear each press and release, and let it go on to the others
static bool cursor_handle(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    actor_cursor_stateful_t* cursor = (actor_cursor_stateful_t*)actor;
    (void)handler;
    if (event->type == ACTOR_EVENT_PRESS) cursor->down |= 1 << event->button;
    else if (event->type == ACTOR_EVENT_RELEASE) cursor->down &= ~(1 << event->button);
    else return false;
    refresh(cursor);
    return false;
}
```

There is more going on here than in a card:

- **It always says `false`.** The cursor is on top, so it is asked before any card. If it said `true`, no card would ever be clicked again. It only listens in.
- **It doesn't ask "is it on me?"** A press is always under the cursor, so there is nothing to work out.
- **It remembers.** Each button has one bit in `down`. Hold two buttons and let one go, and it is still a fist, because one bit is still set. So what it remembers belongs in the actor, not in the handler: the handler is shared and can't change.
- **It doesn't draw.** It picks the look, in `refresh`, and the next paint shows it.

It works with Space as well, and nobody had to write a line for that. The note says "the left button went down", not "the mouse did something".

**One trap.** The table is asked before the cursor is, because the cursor is the table's child. If the table has a handler that says `true` to presses, as in [Pause the game](#pause-the-game), the cursor never hears them and the hand doesn't clench. If you want it to, say `false`.

How can it change its look without a paint function of its own? That is the other half of the story: see [Inheritance in plain C](inheritance-explainer.md#a-real-one-the-cursor-that-clenches).

## Two rules

1. **Said `true`? You may change the tree.** Move the card to another pile, put it in another layer, or free it. Nobody is looking at the tree any more.
2. **Said `false`? Leave the tree alone.** Its children are still being asked.

Get the second one wrong and the walk carries on through a list that has changed under it.

## What does it cost?

Next to nothing on an XT, because nothing happens until something happens. A frame with no click costs one look at an empty queue. A click that nobody wants asks every actor once.

## Try it

`src/DEMO/demo_events.c` is the whole program. It only prints text, so it needs no graphics, no art and no mouse. Call `demo_events()` from `main.c`.

`src/DEMO/demo_mouse.c` does it with a real mouse, or the arrow keys and Space. Each press leaves a mark on the screen, and so does each release, and the hand clenches in between.

## To come

- **Is it on me?** ready made, so that you needn't write `is_on_card`.
- **Buttons that remember.** Press a button, slide off it and let go: the button ought to hear about that, wherever the mouse is by then.
- **News for anyone who asks,** such as "a second has passed". An event looks for the one actor it concerns. News goes to everybody on a list.
