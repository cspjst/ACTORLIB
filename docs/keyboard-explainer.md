# The keyboard explained

You can ask a keyboard two different questions, and they need two different answers:

| | What was typed? | What is held down? |
|---|---|---|
| Good for | menus, names, K for keys, ESC to leave | moving something about |
| Who answers? | the BIOS | a handler in [BIOSLIB](https://github.com/cspjst/BIOSLIB) |
| You get | each key once, in order, and then repeats | yes or no, for any key, right now |
| In ACTORLIB | you ask the BIOS yourself | a mover asks for you |

## Why typing isn't enough

Open any editor and hold down A. You get one `a`, a short wait, and then a stream of them: `a    aaaaaaaa`. Now press B as well, without letting go of A. The `a`s stop.

That is just right for writing a letter. For moving a hand across the screen it is hopeless: one step, a pause, then a judder, and never two directions at once.

The BIOS can't help, because it deals in what was typed. It doesn't say when an arrow key is let go.

## What the keyboard really says

Underneath, the keyboard says more than the BIOS passes on. It sends a number, a **scan code**, when a key goes down, and another when it comes up. The second is the first with 80h added:

| You | The keyboard sends |
|---|---|
| press the left arrow | `4B` |
| keep holding it | `4B 4B 4B ...` |
| let go | `CB` |

A scan code is a place on the keyboard, not a letter. `SCAN_A` is the key beside Caps Lock, whatever is printed on it.

## Listening in

Each time a scan code arrives, the keyboard interrupts the computer, and the BIOS drops everything to deal with it. That is interrupt 9. BIOSLIB's keyboard handler puts itself in front of the BIOS, and it does very little:

1. Read the scan code.
2. Note that the key is down, or up.
3. Hand over to the BIOS, which carries on as if nothing had happened.

So there is always an up to date list of which keys are down, and you can look at it whenever you like:

```c
bios_keyboard_handler_install();
while (playing) {
    if (bios_is_key_down(SCAN_LEFT)) x -= 2;        // for as long as it is held
    if (bios_is_key_down(SCAN_UP)) y -= 1;          // and this one too: diagonal!
    bios_keyboard_flush();
}
bios_keyboard_handler_remove();
```

**Why the flush?** The BIOS still gets every key, and keeps them until somebody reads them. It has room for 15, and after that it beeps at each new one. `bios_keyboard_flush` throws them away. If you want to know what was typed, read them instead, as shown [below](#typing-at-the-same-time).

**If your program stops early,** even on a failed `assert`, the handler takes itself away. Otherwise the next key pressed would jump into a program that is no longer there.

## The keyboard mover

You don't have to write all those `if`s. An actor is moved by its **mover**, and [`actor_mover_keyboard_t`](../src/ACTOR/actor_mover_keyboard.h) is one that looks at the keys. Give it to the cursor, and the arrow keys move the cursor:

```c
actor_constrainer_stop_t screen;
actor_mover_keyboard_t keyboard;

actor_constrainer_stop_init(&screen, 0, 0, GFX_SCREEN_WIDTH - 1, GFX_SCREEN_HEIGHT - 1);
actor_mover_keyboard_init(&keyboard, &screen.base, 4, 2);
actor_set_mover(&cursor->base, &keyboard.base);
```

From then on `actor_update` does the rest. You still install the handler, and flush once a frame.

**The 4 and the 2** are how many pixels to move each frame, across and down. In CGA mode 6, 640 x 200, a pixel is about twice as tall as it is wide, so half as many down looks like the same speed.

**Two keys at once** go diagonally. Left and right together cancel out, and the actor stays put.

## It must have a limit

A mouse driver keeps the mouse on the screen for you. Nobody does that for the arrow keys: hold one down and the actor would sail over the edge and away.

So the keyboard mover must be given a [constrainer](../src/ACTOR/actor_constrainer.h), a rule for where the actor may go. `actor_constrainer_stop_t` stops it at the edges of a rectangle. Above, that is the whole screen, but it could be a card table or a maze's wall.

Leave it out, with `NULL`, and the program stops at once with a failed `assert`. That is checked when the mover is made and never again, so it costs nothing while the game runs.

The limit is for the actor's position. A cursor's position is its [hotspot](mouse-explainer.md#the-hotspot), so the fingertip can reach every pixel. For most actors the position is a corner of the picture, so leave room for the rest of it.

## Other keys, and two players

The arrows are only what the mover starts with. Change them after `actor_mover_keyboard_init`:

```c
actor_mover_keyboard_init(&player_two, &screen.base, 4, 2);
player_two.left = SCAN_A;
player_two.right = SCAN_D;
player_two.up = SCAN_W;
player_two.down = SCAN_S;
```

Now one player has the arrows, the other has W, A, S and D, and they can both hold keys down at once. Some keyboards lose track when three or more keys are held, so try your choice of keys on a real one.

## Typing at the same time

Some keys you want to hear about once, such as ESC to leave. Ask the BIOS for those. Reading the keys also empties its store, so this takes the place of the flush:

```c
bios_key_status_t typed;
bios_key_t key;

for (bios_get_keystroke_status(&typed); typed.pressed; bios_get_keystroke_status(&typed)) {
    bios_wait_for_keystroke_and_read(&key);         // it won't wait, as there is one
    if (key.parts.scan == SCAN_ESC) playing = false;
}
```

Remember that a key held down is typed again and again. That does no harm for ESC, but a gun would keep on firing.

## Mouse or keyboard?

The cursor doesn't care. It has no mouse code in it and no keyboard code either, only a mover, and you can change that whenever you like:

```c
actor_set_mover(&cursor->base, has_mouse ? &mouse.base : &keyboard.base);
```

Everything else works as it did, including [carrying a card](mouse-explainer.md#carrying-something). [Space can do the clicking](event-explainer.md#let-space-click-too). So a program written for the mouse can be used on a machine that hasn't got one.

`src/DEMO/demo_mouse.c` is a whole program that does this. K changes to the arrow keys, M goes back to the mouse, Space clicks, and ESC leaves. With no mouse driver, it starts on the arrows.
