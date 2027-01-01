# ACTORLIB historiography

Why ACTORLIB is the way it is: what was considered, what the measurements said, and who decided. Chapters run in date order; times are GMT. Earlier chapters are only changed to correct facts.

ACTORLIB is the stage-and-actors member of RETROLIB, C99 and 8086 asm under Open Watcom, large model, for the IBM PC, XT and clones. It sits on top of CGALIB, and later MOUSELIB, and exists to turn CGALIB's blitter into a stage for games, starting with dragging and dropping playing cards.

---

## 1. Founding: a stage for the cards (20 Dec 2026, about 17:20–17:50)

### 1.1 The problem as it appeared
CGALIB had just reached a working masked, preshifted card drag at 60 fps on an 86Box XT: strip, slice, save-under, AND and OR blit (CGALIB notes, 20 Dec; CGALIB had no historiography until 24 Dec). The next question was the layer above it. Who owns the sprites, what order are they drawn in, and how do groups of them, such as a pack of cards, get their own behaviour? Jeremy: "next is ACTORLIB a library using the idea of an actor on a stage not the concurrent model though it does enable concurrency not applicable here from my java gamebox work".

### 1.2 What was considered
- **What already exists.** Claude mapped stage concepts onto the CGALIB parts built that week:

  | Stage concept | CGALIB part |
  |---|---|
  | costume | strip |
  | current look | slice, plus the mask strip |
  | the backdrop behind an actor | save-under (block copy and paste) |
  | stepping on stage | `cga_hi_blit_draw` |
  | frame tick | `cga_sync` |
  | budget | the measured ~8.3 ms per moving 40 x 40 actor on an 86Box XT, out of 16.7 ms |

- **Overlap.** Save-unders are only correct if they're restored in the reverse of drawing order. Otherwise one actor's save-under captures another's pixels.
- **z position (Jeremy).** With z, drawing order is ascending z and restoring is descending z. Changing an actor's z means redrawing everything between its old and new place. Claude suggested insertion sort, since there are few actors and they're mostly already sorted, and a fixed tie-break for equal z, such as insertion order, so actors don't swap and flicker.
- **Emulating Java's OOP in C.** Jeremy: "i will use a stage type and have actor managers eg for a pack of cards but how will i emulate the OOP i used in java? perhaps card_manager has-a actor_manager?" Claude's answer: in C, has-a and is-a nearly meet. Embed the base struct as the *first* member, so a pointer to the derived struct is also a valid pointer to the base. That's `extends`. Each class gets a `static const` table of function pointers, and the base holds a pointer to it. That's virtual dispatch and overriding. `super.update()` is a direct call to the base function. Use extra ops tables for interfaces, and plain members or pointers for true has-a parts. Claude recommended embedding `actor_manager_t` first in `card_manager_t`, with the strips held as borrowed has-a pointers.
- **Cost on an 8088.** A virtual call in the large model is a far call through two far pointers, a few dozen clocks per manager per frame, nothing beside the ~8 ms of a moving actor. So dispatch happens only at manager level, and per-actor inner work stays as direct calls.

### 1.3 What was decided, and by whom
Jeremy decided:
- a stage type;
- actors with a z position;
- actor managers for groups of actors, such as a card manager for the pack.

Embedding with ops tables, and the z rules, are Claude's recommendations, recorded here for Jeremy to accept or change. Jeremy asked for the repo to be set up with its `claude/` folder and for this discussion to go into the history.

**What it adds up to:** ACTORLIB starts as a design, not code. A stage owns strips and draws actors in z order with save-unders. Managers give groups of actors class-like behaviour through embedded base structs and const ops tables. The cost model comes from CGALIB's measured blit.

**Sources:** Claude Code session 245936a3 (CGALIB, 20 Dec 2026), in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-CGALIB/`; CGALIB `src/BENCH/blit_bench.md` (86Box XT run, 20 Dec 2026); CGALIB `claude/cgalib-notes.md` (20 Dec handover).

---

## 2. A graphics layer before the actors (20 Dec 2026, about 18:20–18:30)

### 2.1 The problem as it appeared
Before any stage or actor code was written, Jeremy wanted the actor code kept clear of the adapter: "the first thing we need is #define file for the cga_ and cga_hi_ functions that we will use that convert them to uniform graphic functions that way we can build against hercules or incolor for example but keep same actor code".

### 2.2 What was considered
- **Calls alone aren't enough.** Claude pointed out that actor structs would hold CGA types (`cga_hi_bmp_strip_t`, `cga_hi_bmp_slice_t`), so renaming only the calls would still leave `cga_hi_` in `actor_t`. Jeremy: types are converted too.
- **The save-under buffer.** `cga_hi_block_copy` / `_paste` take a raw `char*` and a packed `uint32_t` position. CGALIB's drag test uses a `cga_hi_bmp_t`'s `blocks[0]` as the buffer. Its size depends on the adapter: `((w + 7) >> 3) * h` for 1 bpp CGA hi and Hercules, four planes on InColor. A card-sized block covers the preshifted blit only because the card art has an 8-pixel margin (CGALIB `BENCH/blit_bench.md`).
- **Other leaks, surveyed by Claude on Jeremy's question:** screen size (640 x 200 against 720 x 348, and nothing clips); the packed point (`cga_point_t`, `0xYYYYXXXX`); mode set (BIOS mode 6 against Hercules' direct CRTC programming); alignment granularity (8 on all three); mouse range and Hercules' 40:49h mode-byte trick for MOUSE.COM; frame rate (60 Hz against about 50 Hz, so the CGA budget is a CGA figure); per-adapter art and aspect; colour.
- **The prefix.** Claude recommended `gfx_`: it names no adapter, nothing in RETROLIB uses it (grep of all seven repos), it stays apart from ACTORLIB's own `stage_` / `actor_`, and it's short for inner-loop calls. `actor_gfx_` was rejected because the layer might later leave ACTORLIB.

### 2.3 What was decided, and by whom
Jeremy decided:
- a `#define` layer that converts both the calls and the types;
- a save-under size macro;
- screen-size macros, a point type with a pack macro, and enter / leave graphics-mode names;
- the `gfx_` / `gfx_*_t` / `GFX_` naming;
- the header split: actor code includes only `gfx.h`, which includes one mapping file per adapter (`gfx_cga.h` first), chosen by a build define.

Mouse range, frame rate, per-adapter art, alignment and colour were raised and left for when a second adapter exists. The specification is the Trello card https://trello.com/c/mx1qEpfA. The card art came across from CGALIB to `img/CARDPACK.CG8` in the same session; CGALIB's `bin/` copy is legacy.

**What it adds up to:** the first ACTORLIB code to be written is not the stage but a thin naming layer under it, so that the stage, actors and managers are written once against `gfx_` names and CGA becomes one mapping file among possible others.

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (20 Dec 2026); Trello card https://trello.com/c/mx1qEpfA (created 18:21 GMT, last edited 18:27 GMT); CGALIB `src/TEST/test_cga_blit.c` lines 375–383; vendored `src/include/CGA/HI/cga_hi_blit.h` and `CGA/cga_types.h` (CGA 0.1.9).

---

## 3. The cast planned, and the graphics layer built (21 Dec 2026, about 20:00–21:25)

### 3.1 The problem as it appeared
The `gfx_` layer was specified but not written, CGALIB had moved on to 0.2.1 (race or chase sync, one-pass draw, paste and copy in one call), and "actor" was still only an idea. Jeremy chose to plan the types before writing any: "lets imagine an actor_t [...] how best in C do i then extend it to a card_t with a z layer value".

### 3.2 What was considered
- **Extending a struct.** The base held by value as a named first member, against Open Watcom's unnamed struct member. The unnamed form reads better (`card->pos`) but isn't C99 and leaves nothing to take the address of. With the named form, `&card->actor` is a type-checked upcast.
- **Where z belongs.** Jeremy's first question put z in `card_t`. In `actor_t`, the stage can order actors from different managers together.
- **Image handlers (Jeremy's idea).** An actor holds an `image_handler_t`, and factories make the kinds: single, animation, flip. Claude sketched it as an interface, a struct whose first member is a function pointer, that picks an image but never draws. Turning a card by swapping shared handler pointers was dropped for a flip handler, because the caller would have had to know both handlers.
- **An image manager (Jeremy's idea)** to load and cache art and hide its bitmap type. Claude's sketch has it own the strips, in place of the stage owning them (chapter 1).
- **A failed drop.** Jeremy asked whether the mover that takes an actor home should be a concrete `mover_t`. Claude proposed concrete, and general enough for dealing too, until there's a second kind.
- **The grey in the demo.** Claude first built a 16,000-byte buffer and pasted it, as CGALIB's test does. Jeremy: "why not use the cga_fill_vram_banks for the gray?" The fill needs no buffer, and gave the same screen byte for byte. It became `gfx_fill_rows`, named for rows because banks are CGA's own layout.

### 3.3 What was decided, and by whom
Jeremy decided:
- z is fundamental to `actor_t`, and types extend by struct has-a struct;
- what accepts a drop is a `drop_site_t`; one actor is dragged at a time, "not yet at least" runs of cards; no picking up another card during a glide home;
- ACTORLIB draws its own mouse pointer, "for speed and freedom": an actor with the top z, not drawn during a drag or a glide, so only one thing moves per frame;
- the target is a standard 4.77 MHz IBM XT: "we're going to *try* and make this work [...] I've seen GEM do it". 86Box, a faithful XT with CGA, is the evidence until the real one is tested;
- a `backdrop_manager_t`, and dirty rectangles later;
- the order of work: the graphics layer, then the image types, then the rest;
- Claude writes the graphics layer: "you can do the heavy lifting on gfx_ compatability layer for cga". Chapter 2 had left it for Jeremy to write.

The image handler, image manager and mover designs are Claude's sketches, still for Jeremy to accept or change.

### 3.4 What the checks said
`test_gfx` uses only `gfx_` names and compares the screen byte for byte. Its first 14 checks passed in DOSBox-X, and Jeremy ran it on 86Box: "works on 86box". A 15th check, for `gfx_fill_rows`, passed in DOSBox-X. The card circle on `gfx_` calls gave the same 16,000 bytes as CGALIB's own. Jeremy didn't ask for an 86Box run of those two: "I'm happy it will work too".

**What it adds up to:** ACTORLIB has its first library code, a naming layer that costs nothing at run time, and a real demo running on it without naming the adapter. Above it, the shape of the actor is settled, while how it gets its image is sketched but not decided.

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (21 Dec 2026); commits 39b223b, 6bd8084, 49cdf4e, ad10cee, 30636ed, fbe9634, 89e8623; the Trello board https://trello.com/b/hCMGm98o/actorlib; `resources/actorlib-relationships.svg`.

---

## 4. The actor tree (27 Dec 2026 – 1 Jan 2027)

### 4.1 The problem as it appeared
Chapter 3 left the cast planned and only the graphics layer written. The first real type, a mouse cursor, was scaffolded on 27 Dec, and raised the questions the plan had left open: what is an actor in C, who owns what, and how does each type behave differently?

### 4.2 What was considered
- **Ownership.** Jeremy went back to QUESTLIB, the DOS text adventure library from 2025, whose `quest_composite.h` already had the base struct first and a tree of parents and children. An arena owned its objects. Jeremy wanted the parent to own its children, which "will self register", and knew that ruled the arena out.
- **Overriding.** QUESTLIB tags each object with its type. Claude had recommended const function tables at the founding (1.2), and here they were taken up: first for teardown, so that a parent can free a child whose type it doesn't know, then for paint and update.
- **Moving a child.** Add and remove no longer fitted once children registered themselves. Jeremy chose one call, `actor_component_set_parent`, as in Qt.
- **Position.** Fixed point was tried first. FXPLIB's 10:6 stops at 511 and mode 6 is 640 wide, so `pos` became whole pixels, and fractions belong to whatever moves the actor.
- **Movement.** Jeremy: "i like my virtual update and setting a move handler that can be shared". A mover is const and borrowed, and works from a count of frames. The orbit was the first: "the orbit is the parent its children are offset".

### 4.3 What was decided
- `actor_manager_t`, planned in chapter 3, is gone: the composite does its job, so a pile of cards is an actor that owns its cards.
- The compile-time checks that `base` comes first were removed: "overkill".
- Graphics gets demos, not correctness tests. Those are for libraries such as FXPLIB.
- The cursor will follow the mouse through a mover, not its own update.
- The function tables, `ops` until 1 Jan, are called `ftable`, Jeremy's choice over Claude's `vtable`.
- Randomness, and before it fixed point, became libraries of their own: PRNGLIB and FXPLIB.

### 4.4 What the XT said
The cursor demo sways a stage, turns a ring under it and draws five masked cursors: 30 frames a second on Jeremy's XT. "thats a hell of a lot of animation for an ibm xt".

**What it adds up to:** ACTORLIB has its core: a tree of actors that own, paint, update and move whatever is below them, and a first type built on it. On 1 Jan it also gained pages for newcomers, including one that explains the inheritance with pets, and a public list of what is written and planned (`docs/modules.md`). The stage, the cards and the mouse are still to come.

**Sources:** Claude Code sessions in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (27 Dec 2026 to 1 Jan 2027); commits df73668, 4fc6a53, c49a36d, 7e0f205, f6d0760, 1076c0f, 04b00b7, bd582b6, 947a283, 4cb3473; https://github.com/ifknot/QUESTLIB; `claude/actorlib-notes.md`.

---

## 5. The mouse, the edges and the layers (1 Jan 2027, about 16:00–17:15)

### 5.1 The problem as it appeared
The cursor was an actor, but nothing moved it. Following the mouse raised four questions in turn: what happens at the edge of the screen, how the cursor carries something, what goes over what, and where the hotspots come from.

### 5.2 What was considered
- **Edges.** Claude first proposed keeping the mouse in with the driver's range functions. Jeremy: "limiting was always meant to be part of the grpahics", with "bounding functions passed to blitters", an idea never finished in CGALIB; "the constraints idea in sim was most mature". It became two things: a constrainer, from RETROLIB's SIM, says where an actor may be, and a bounder, in CGALIB, says which pieces of its picture show. Hanging off an edge and wrapping round a torus turned out to be one problem, drawing part of an image.
- **Carrying.** Claude's first design gave the mouse mover a grab offset, and worried about two readings of the driver in one frame. Jeremy: "the cursor should parent the picked item and be its mover". Children already moved by the same amount as their parent, so both problems disappeared. Jeremy had met the jump the offset was meant to cure in Java, some 20 years before.
- **Layers.** With children painted over their parent, a carried card hid the hand. Claude gave the cursor a paint order of its own. Jeremy asked for something general: z for parents and children together, 0 at the top and FFFF at the bottom, depending on whether the parent is visible.

### 5.3 What was decided
- The mover holds the constrainer (Jeremy).
- A parent is painted among its children, by z. `visible` hides only the actor itself (Jeremy), so a hidden parent is still a group. A type's `paint` therefore draws only itself.
- The cursor stays visible while it carries something, replacing the decision of 21 Dec (3.3) to hide it.
- Cursors are made from a set, which loads pictures, masks and hotspots together: Jeremy's idea of a loader for cursors, and Claude's that it load the whole set.
- No checks in code that runs every frame: "its overkill every cycle counts".
- Long calls have one argument to a line, as it "leaves room for comments": now in the shared style guide.

### 5.4 What the checks said
In DOSBox-X, the bounders matched a slow reference at 1,554 positions each, and Claude's throwaway test of the cursor, mover, layers and set passed all 84 checks. Jeremy on the card that hangs and wraps: "excellent pretty good 60fps". The mouse demo has not been reported on, and nothing here has been timed on the XT.

**What it adds up to:** the cursor is finished in its simple form, and a card can be carried, though nothing yet decides what is picked up or where it lands. That needs clicks, and the drag and drop manager.

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (1 Jan 2027); commits 35e1ed6, 08ba81d, 0892872, 9cb5364, 843fc5e, 594e1cb; CGALIB 461f14e; `claude/actorlib-notes.md`.

---

## 6. Events, the ring and the cursor that clenches (1 Jan 2027, about 17:15–20:45)

### 6.1 The problem as it appeared
The cursor could carry a card, but nothing told a program that a button had been pressed, and an XT with no mouse could do nothing at all.

### 6.2 What was considered
- **Who hears a click.** A handler for the mouse, or something general. Jeremy: "i know we only have mouse buttons at the moment but i sense we should abstract it". So events are named for what happened, not for the device, and Space can send the same press as the left button.
- **How events travel.** Jeremy: "events come into the system and are passed on to actors unless they belong to the actor". The handler sits on the actor beside the mover.
- **Where an actor is.** Hit testing needed bounds that moved with the actor ("bounds must move!"). Claude wrote a union of `pos` and `size`; Jeremy pointed out that `gfx_rect_t` already had both parts.
- **Asking or being told.** Claude first asked the driver once a frame. Jeremy had wanted the driver's interrupt and a ring buffer since December, and got them "at last!". He first wrote INT 9 for INT 33h, and the keyboard ring that suggested went on the Maybe list.
- **The stateful cursor.** It extends the simple cursor and swaps what its parent is holding, so it needs no paint of its own. Jeremy: "it brings joy to my OOP heart!"

### 6.3 What was decided
- The INT 9 handler lives in BIOSLIB, and is lean: is this key down, and no more.
- A keyboard mover must have a constrainer.
- Installing and removing handlers is the stage's kind of housekeeping, so it is not built anywhere else meanwhile.
- No Watcom DOS headers in library code: the handlers are in assembly. Inline assembly uses `;` for line comments and numbered `//` for sections, now in the shared guide.
- Next, a draggable actor that `card_t` extends, with its pictures lent by an image manager. Claude had suggested one shared drag handler for all the cards; Jeremy's type can remember where its card came from, and a shared handler can't.

### 6.4 What the checks said
- BIOSLIB 0.10.0 overwrote memory, because its assembly named variables without loading DS. Jeremy recognised it: "the old explicit DS bug we found in cga lib lookup table". The audit now looks for it.
- Two handlers that both tidy up at exit could undo each other if removed in the wrong order. Found while designing the second, and fixed in BIOSLIB 0.11.1.
- All of it passes throwaway tests in DOSBox-X, and the mouse demo runs at 59 frames a second at about XT speed. Jeremy: "clicks work". None of it has run on the XT, which can't be reached until the spare room is cleared.

**What it adds up to:** every part that dragging leans on now exists: events to pick up and drop, a cursor to carry, and a fist to show it.

**Sources:** Claude Code session in `~/.claude/projects/-Users-jeremythornton-dosbox-cspjst-ACTORLIB/` (1 Jan 2027); commits 6fff795, a6c955d, 7e05173, ed30d9d, 0c548ab, bddfabf, bc6647e; BIOSLIB 854532f; MOUSELIB 0b1a6ba; `claude/actorlib-notes.md`.
