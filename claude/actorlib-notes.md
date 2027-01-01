# ACTORLIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Start here (2 Jan 2027): one card, one hand

Everything is committed and nothing is half written. Next is dragging and dropping, starting with a single card. Decided (Jeremy, 1 Jan):
- a plain actor stands in for the stage and is the card's parent. Picking the card up makes it the cursor's child, and dropping it gives it back;
- a draggable actor type, which `card_t` extends with a face and a back. This replaces Claude's suggestion of a shared drag handler, which couldn't remember where each card came from;
- `image_manager_t` owns the pictures and lends pointers to the actors;
- dirty rectangles wait: the demo does its two save-unders, card and hand, by itself.

The order, each in a small form (Claude's sketches; Jeremy hasn't yet said to write them, so ask):
1. **`image_manager_t`** (https://trello.com/c/peb6S7GA). `costume_t` is an image and its mask, lent to an actor to wear (Jeremy chose the name, 1 Jan; it was `look_t`, and still is in the planning notes of 21 Dec below); `image_manager_new(capacity)`, `image_manager_load(manager, path, cell_height)`, `image_set_costume(set, cell, mask)`, `image_manager_free`. The same file or picture gives back the same pointer. Nothing is dropped from the cache: free it after the actors. Leave the cursor set alone for now.
2. **`actor_draggable_t`**: `actor_t base`, the cursor that carries it (borrowed), and home: the parent and place it was picked up from. Like `actor_cursor_stateful_t` it has its own event handler, set by its init. A press inside its bounds: remember home, become the cursor's child, return true. A release while held: go back to a parent, return true. The cursor is asked first and passes events to its children, so a held card always hears the release.
3. **`card_t`**: `actor_draggable_t base`, `const costume_t*` face and back, `is_face_up`. It only paints.
4. **The demo:** put back what was under the hand, then under the card; save and paint the card; save and paint the hand.

Watch for:
- `actor_draggable_t` needs `bounds.dim` set to the picture's size, or nothing is ever on it;
- a held card's own mover would fight the hand: set it aside while it is held;
- a card can hang off the edge while held: `gfx_blit_draw_bound` and the block calls with `gfx_bound_hang`;
- 21 Dec's "x in steps of 2" for dragging needs the step constrainer, which isn't written; the mouse mover takes a constrainer;
- `CARDPACK.PBM`: cells 40 x 40, faces 0 to 51, mask 53, backs 54 to 59.

**`dos/` (Jeremy, 1 Jan)** is ready to copy to a CF card: `BIN` has each demo as its own program (`HAND` is demo_mouse, `ORBIT` demo_cursors, then `CIRCLE`, `FIRST`, `EVENTS`, `PETS`), and `IMG` a copy of `img/`. They are built by hand, by pointing `main.c` at each demo in a scratch copy: rebuild them, and copy the art again, when either changes. Run them from inside `BIN`. Jeremy's XT has a VGA card at present: mode 6 then runs at 70 Hz, so 70 frames a second is the most to expect, and 60 on a CGA.

**On the XT, VGA card (Jeremy, 1 Jan, late):**
- `HAND`: 68 to 69 frames a second. The hand "submarines" in the top left, in the upper fifth or so, lines 0 to 40. So a redraw takes about 3.7 ms, not the 0.7 Claude had guessed.
- `FIRST`: smooth. It waits the same way, but its hand never goes above line 39.
- `ORBIT`: 81,920 positions in 3,069 ticks, 2,057.6 us each; 538 frames in 452 ticks, 21 a second, the pause before leaving included. So moving five cursors takes 10.3 ms of a 14.3 ms refresh. Probably 3 refreshes a frame (23); under 28.6 ms in all it would jump to 35. Worth finding out where 2 ms a position goes, and where HAND's 3.7 ms goes, before dragging cards.
- `CIRCLE`: 58 cards placed and drawn in 6 ticks, 330 ms: about 5.7 ms a card, give or take 1, as a tick is 55 ms.

**The optimiser is off in all ten libraries (found 1 Jan, late; ACTORLIB is now `-d1` at Jeremy's request, the other nine still `-d2`).** `-d2` in `CMakeLists.txt` makes Watcom ignore `-ox -os`, in whatever order they come; `-d1` doesn't. Every C function since the start was compiled like that; the assembly isn't affected. ORBIT's moves in a scratch copy, DOSBox-X at 315 cycles, same check sum each time: now 1,734 us each (the XT says 2,058); `-d1` 1,270; `-d1 -dNDEBUG` 1,147; `-d1` with more inlining (`-ot -oe=40`) 1,272, so no help. CMake's own debug flags add a `-d2` too, but the later `-d1` wins. Changing it means testing and releasing every library again, as the optimiser may show up faults in inline assembly that the plain code hid. ACTORLIB at `-d1` in DOSBox-X: no warnings; the keyboard, mouse ring and cursor tests give the same results as at `-d2`; all six demos run, `HAND` at 70 frames a second as a VGA and 59 as a CGA. Waiting on the XT: `HANDD1.EXE` and `ORBITD1.EXE`, on the CF card's D partition (CF_CARD_D on the Mac) beside the `-d2` ones. That card's `HAND.EXE` was still the build from before the VGA sync on 1 Jan, 22:30, so check which one Jeremy's "no more submarines" was.

**`demo_card` (Claude, at Jeremy's request, 1 Jan, late):** the king of hearts as an actor, on the paths of CGALIB's `test_hi_blit_drag`, free and then synced; the times go to `CARDTIME.TXT` too. Its `king_t` is the demo's own, not the planned `card_t`. Built as `CARD.EXE`, in `dos/BIN` and on the CF card.
- DOSBox-X, 324 cycles, free: 7.6 to 7.7 ms a frame as a CGA, against CGALIB's 6.7 for the same paths and setting without actors: so about 1 ms for the actors. 7.1 as a VGA.
- Synced: 60 as a CGA (chasing only, as DOSBox-X can't race there), 70.7 across and 65 up and down and diagonal as a VGA.
- The cutoffs, 50 on a CGA and 60 on a VGA, count on the card's rows being drawn in order, so only the bottom row has to beat the beam. CGALIB's 70 is more cautious. On a VGA there is no cutoff that holds full speed everywhere: a redraw over about 6.5 ms leaves a band (tops 46 to 60) that drops frames. Dragging a card on a VGA will have this too, and the hand on top makes it worse.
- **On the XT (Jeremy, 1 Jan: "over the moon!"), frames a second, free then synced:** horizontal 152.2, 69.6; vertical 153.3, 68.1; diagonal 153.3, 68.1. The synced rate says it is the VGA card. So about 6.5 ms a frame, faster than DOSBox-X's 7.1, leaving nearly 8 of a VGA's 14.3, and few frames are lost in the band. No tearing anywhere: "all 3 syncs rock solid no flicker". So the cutoff of 60 holds on a VGA; a CGA card is still to try.
- **The step (Jeremy, again):** 2 pixels across at least, as decided 21 Dec. `CARD` keeps 1, to match CGALIB's test. With the picture's left edge always even, 4 of the 8 shifted copies would do, half the memory: for `image_manager_t` to consider.

**`ORBITD1` on the XT (Jeremy, 1 Jan, late):** 81,920 positions in 2,061 ticks, 1,381.8 us each, against 2,057.6 at `-d2`: a third less. But 648 frames in 536 ticks, 22 a second, against 21: still 3 VGA refreshes a frame. In DOSBox-X at 324 cycles, with no wait at all, a frame takes about 20 ms: roughly 6 to move the five cursors, so 13 or so to draw them, 2.7 a cursor of 16 x 8, when a 40 x 40 card takes 6.5 in all. The wait isn't to blame: the VGA wait gives the same rate. With a scratch CGALIB at `-d1` it is 18 ms instead of 19.7 (600 frames in 197 ticks, not 215), no warnings: worth having, but not enough by itself to fit 2 refreshes. So the cost is probably in what surrounds each small draw, and it is the hand's cost too. (Seen on the way: `demo_cursors` says its circle's top row is 35 and that it races; the code makes it 31, above the cutoff of 32, so it chases.)

**The cure (Claude, at Jeremy's request):** `demo_mouse` chases the beam near the top, above line 40 on a CGA and 60 on a VGA. CGALIB 0.4.0 has `cga_sync_vga_init` and `cga_sync_area_vga`, which wait by the timer chip, as a VGA's lines are too quick for an XT to count. **It works on the XT with the VGA card (Jeremy, 1 Jan): "no more submarines".** Still 68 frames a second, so the longer wait costs nothing. To try: the new `HAND` on a CGA card. Claude expects the old `HAND` to sink on a CGA too, in about the top tenth. `ORBIT` doesn't use the VGA wait.

In tests, DOSBox-X's `autotype` now and then loses a key, in a program with none of our code too: repeat a run that sticks before blaming the program.

## Audit (24 Dec 2026)

Audit against `claude/retrolib-new-repo.md` (Claude, at Jeremy's request, 24 Dec 2026); committed 25 Dec.
- version files added: `src/ACTOR/actor_version.h.in` and `.c`, with minimum-version checks for CGA 0.2, MOUSE 0.2, ENV 0.0 and BIOS 0.9
- CMake: `ACTOR/*.c` is the library code, and `MAKE_LIB` is an option, default OFF; ACTOR.lib builds with it ON
- README: Minimum column, MOUSELIB linked, and the Design line no longer says there's no library code
- `@author` added to 5 files; the historiography's chapter 1 no longer cites a CGALIB historiography, which didn't exist until 24 Dec
- Builds with MAKE_LIB OFF and ON, with no warnings.
- Jeremy's decisions on the audit (24 Dec): ignore the generated Makefile everywhere, one standard .gitignore, tidy up (except *.old), bump CGALIB, fix the warnings, the unified description in DSALIB, and the guide and audit script referenced from the agreement. `claude/retrolib-audit.sh --github --build` now prints ok for all eight repos.
- bin/Makefile untracked; CGALIB 0.2.2 re-vendored (CGA.lib built from CGALIB with `MAKE_LIB` on, and its headers, which differ only in the version and @author headers)
- `transfer.sh` and `vendor.sh` (Claude, at Jeremy's request, 24 Dec), identical in every repo: transfer.sh releases the library to lib/ and include/ from its own MAKE_LIB=ON build, refusing on any warning; vendor.sh copies a sibling's release in and updates the README table. Tested end to end in a scratch copy of all eight repos. ACTORLIB has no release yet (nothing vendors it).
- Style fixes to the draft C style guide (DSALIB/claude/retrolib-c-style.md, Jeremy's decisions of 25 Dec), across all eight repos: 200 `if(` / `for(` / `while(` / `switch(` to `if (`, 19 `f(void)` to `f()`, 2 `void *p` to `void* p`, tabs expanded (465 lines, tab stop 4), one `} else {` joined. Machine code checked identical before and after for every changed file that builds, apart from assert line numbers in DOSLIB's test. The audit now checks these rules. CGA re-vendored from CGALIB's new release.
- Releases and style guide (25 Dec): BIOSLIB 0.9.1, DOSLIB 0.8.5, ENVLIB 0.0.2 and MEMLIB 0.6.2 re-released with transfer.sh at Jeremy's request, and every consumer re-vendored from them (ENV←BIOS, MEM←DOS, CGA/MOUSE/ACTOR←BIOS+ENV), so vendored copies carry the renamed names. `retrolib-c-style.md` signed off by Jeremy and copied to every claude/ folder and the cspjst root; the agreement, setup guide and CLAUDE.md point to it, and the audit checks it is identical everywhere. The audit's vendored check now compares the files and the .lib, not only the version string.

## Handover (1 Jan 2027, later): docs, and the plan on Trello

- **`docs/`** holds pages reached from the README, for retro programmers who know C and DOS (Jeremy chose a folder over the GitHub wiki). `docs/getting-started.md` is the first. It walks through `src/DEMO/demo_first.c`: keep the two the same. `docs/inheritance-explainer.md` explains the inheritance model simply, with pets, from `src/DEMO/demo_pets.c`: same rule. `docs/modules.md` is the list of modules, written and planned, and a working document: **Trello mirrors it**. Every module has a card (the clock watchers share the clock's), and its status follows the card's list: Done is Written, Todo is Next, Backlog is Planned. Change both together. Trello links stay off the page, as the board is private. Other pages suggested: actors, movers, graphics.
- **README:** new description, gallery above the design, one column headed by its graphics mode, GIFs only.
- **Root kept short:** scripts, clangd settings and `README.md.in` are in `src/` (see LIBFORGE's notes).
- **New cards:** `stage_t` (the core game/app abstraction), `collision_detector` (a general interface; bounding box is one implementer), `dirty_rectangle_manager`, clock and `clock_watcher` (countdown and others implement it), label, and a ticking clock demo.
- **More new cards:** `dice_t` (needs PRNGLIB), `event_publisher_t` and `event_watcher_t` (Jeremy: start them in ACTORLIB), `newtonian_mover`, and `newtonian_collider` (Jeremy: it holds a collision detector, it isn't one).
- **`actor_constrainer_t`** (`actor_constrainer.h` / `.c`, started 1 Jan 2027): from Jeremy's RETROLIB `src/SIM`, where a constrainer function is passed to the update. Limits go on positions before drawing, so the blits never clip. `actor_constrainer_stop_t` is written; wrap, step and bounce are planned. The mover holds it, not the actor (Jeremy, 1 Jan): each kind of mover that wants one has a pointer, so `actor_mover_t` and the orbit don't change. The mouse mover takes one, or NULL.
- **The mouse (Jeremy, 1 Jan):** two separate parts. The cursor is an actor, polled every frame by a mover; only buttons are events, no move events. `docs/mouse-explainer.md` is started, not finished, and not linked from the README yet.
- **Edges (1 Jan):** CGALIB 0.3.0 vendored, minimum raised to 0.3.0. Its bounders let an image hang off the edges or wrap round them: `gfx_bound_hang`, `gfx_bound_torus`, `gfx_blit_draw_bound`, `gfx_block_copy_bound`, `gfx_block_paste_bound`. The constrainer decides where an actor may be, the bounder what shows. The cursor paints with `gfx_bound_hang`, so its hotspot reaches every corner.
- **Mouse mover written (Claude, at Jeremy's request, 1 Jan):** `actor_mover_mouse.h` / `.c`. Polls the driver once a frame, applies an optional constrainer, and moves its actor. No grab offset.
- **The cursor carries (Jeremy, 1 Jan): "the cursor should parent the picked item and be its mover".** Picking up is `actor_set_parent` to the cursor, and `actor_move_by` keeps the distance. The cursor goes on top by its z (next item). Claude's throwaway DOSBox-X test: 35 checks, 0 failed (corners, carrying, dropping, constraining, paint order, save-under at the edges).
- **z and visible (Jeremy's idea, 1 Jan; Claude wrote it at Jeremy's request):** 0 is the top layer, FFFF the bottom, 8000h the default. A parent is painted among its children: over those with a higher z, under the rest. `visible` hides only the actor itself. A type's `paint` now draws only itself: `actor_paint` walks the children, and `actor_base_paint` draws nothing. `actor_set_parent` and `actor_set_z` keep the children in z order, so nothing is sorted while painting; use them, not `actor_component_set_parent`, for actors. z orders a family, not the whole stage.
- **Cursor set (Jeremy: "because cursors need hotspots i was inclined for them to have their own loader", "yes a set"):** `actor_cursor_set.h` / `.c`, written by Claude. Loads the PBM and the POS together, and fails if they don't match. Cursors are made from `(parent, set, n)` and borrow the set. It replaces Jeremy's stub `actor_cursor_simple_load_pbm`. `cell_height` is an argument, so that the picture gives the count and the POS file is checked against it.
- **Stateful cursor (Jeremy: "a stateful mouse eg clicked, released, busy"):** `actor_cursor_stateful.h` / `.c`, written by Claude at Jeremy's request. It extends `actor_cursor_simple_t`, whose picture, mask and hotspot are swapped when the state changes, so painting costs nothing extra. It has its own event handler, which always returns false. A root handler that takes presses hides them from it, so `demo_mouse`'s stamper now returns false. Clicked while any button is down; busy is set by the program and wins; afterwards it shows the buttons as they are. For this `actor_cursor_simple_init` gained an `ftable` argument, and `actor_cursor_simple_paint` is public.
- **Cursor art:** `CURSORS.PBM` has 8: 0 to 4 Jeremy's; 5 a fist from the palm side, 6 from the back (the clicked look, Jeremy: "yes thats it"), and 7 an hourglass, drawn by Claude. All three have the hand's hotspot, 3 1.
- **Don't trust Watcom's `_heapchk` or `_heapwalk` here:** after one `malloc`, before any of our code, they report a damaged node. To look for leaks, count how many blocks fit before and after.
- **Demo:** `src/DEMO/demo_mouse.c`, the hand over grey; `main.c` runs it at present.
- **Events (Jeremy, 1 Jan):** `actor_event_handler_t`, planned: a handler on the actor, beside the mover (https://trello.com/c/Gc5rNxjB). An event comes in at the root; each actor is offered it, keeps it if it is its own, and otherwise passes it on to its children (Jeremy confirmed this reading). Events are named for what happened, not the device, so Space can click too (Claude's suggestion). **Started:** `actor_event.h`, and in `actor.h` the handler, `actor_set_event_handler` and `actor_send_event`; `docs/event-explainer.md` (draft) goes with `demo_events.c`: keep the two the same. `actor_event_mouse_send` and `actor_event_key_t` send presses and releases, called once a frame; the event is where the cursor is. **The mouse goes through a ring (Jeremy: "at last!"):** the driver's interrupt (INT 33h, function 0Ch, by MOUSELIB 0.3.0's `mouse_handler`) offers each button change to a `dsa_isr_char_ring_t` of 16, and `actor_event_mouse_send` polls it once a frame. One byte each, the driver's event mask, as the place is the cursor's. Claude first polled functions 5 and 6. The interrupt side is assembly: in C, Watcom reads our variables through `ss:`, which there is the driver's stack. A driver reset drops the handler: install after it. Jeremy tried the demo with polling ("happy w demo"), before the ring. Keyboard ring: a Maybe card (https://trello.com/c/vsjdRTod). Checked in DOSBox-X with a pretend driver, and by Jeremy with a real mouse ("clicks work"; which machine not said). `demo_mouse` stamps each press and release. To come: ready made hit testing, a button hearing its release after the pointer has left it.
- **One position (Jeremy, 1 Jan):** an actor's position is `bounds.point`, and its size `bounds.dim`; there is no `pos`. Claude first wrote a union with `pos` and `size`; Jeremy pointed out that `gfx_rect_t` already has the parts. A cursor's `bounds.point` is its hotspot, so its bounds don't fit its picture: dirty rectangles must work from `actor_cursor_simple_corner`.
- **`stage_t` is for the housekeeping (Jeremy, 1 Jan), which is why it is being held back:** install and remove calls "is the kind of house-keeping i envisaged for stage". Until then the program does it, and `demo_mouse.c` shows the whole list, in an order that matters: set the graphics mode, reset the mouse driver, install the mouse events and the keyboard handler; each frame empty the BIOS's keys, send the events, update, sync, restore and save under the cursor, paint; then remove both handlers and leave the mode. Don't build pieces of it elsewhere.
- **Keyboard (Jeremy, 1 Jan):** BIOSLIB 0.11.1 vendored (0.10.0 overwrote memory: don't use it), with an INT 9 handler: `bios_is_key_down` (held). Single presses come from the BIOS (INT 16h), as `demo_mouse` does; `bios_is_key_pressed` was removed (Jeremy: keep it lean). `actor_mover_keyboard_t` (Claude wrote it at Jeremy's request) moves an actor by dx, dy a frame while its keys are held, so the cursor works without a mouse (https://trello.com/c/7qnIJotU). It must have a constrainer (Jeremy: no unconstrained keyboard mover), asserted at init. Arrows by default, changeable after init; the program installs the handler; constant speed. `demo_mouse` has K and M to change movers. 22 checks passed in DOSBox-X, and the demo ran at 59 fps at 315 cycles. On a fast machine `gfx_sync_area` lets the loop round twice a frame (120 fps), so the hand goes twice as fast: Jeremy wants a pace checker in the clock for this (https://trello.com/c/I0gERyNT). `docs/keyboard-explainer.md` is a draft (Claude), not linked from the README. Not tried on 86Box or the XT. Key events are in Maybe. Two more ideas Jeremy found interesting have no cards: actions instead of keys ("fire" is Space or the left button), and focus for typed text.
- **Randomness became its own library,** PRNGLIB.
- **Before a first release:** `ACTOR.lib` is built from `ACTOR/*.c` only, so it leaves out `GFX/gfx_cga.c`. Jeremy knows.
- **Next: dragging and dropping.** See "Start here" at the top. The cursor stays visible while it carries something (Jeremy, 1 Jan, replacing his 21 Dec decision to hide it).

## Handover (1 Jan 2027): actors, the cursor, movers

- **`actor_t` (`actor.h` / `.c`, workshop f6d0760, 1076c0f, 04b00b7):**
  - it embeds `actor_composite_t`, so an actor owns actors;
  - The position (`pos` then, `bounds.point` since 1 Jan) is a `gfx_point_t` in screen pixels. Jeremy tried fixed point first; 10:6 stopped at x = 511 of 640;
  - `actor_ftable_t` (was `actor_ops_t`; Jeremy chose `ftable`, for function table, 1 Jan 2027) extends the component's ftable with virtual `paint` and `update`;
  - `actor_base_paint` paints the children in order, and `actor_base_update` runs the actor's mover, then updates the children;
  - the movers: `actor_mover_t` is const, borrowed and shared, and works from a `tick`. `actor_set_mover`, and `actor_move_by` / `_to`, which move everything below too.
- **`actor_orbit_t`** (`actor_orbit.h` / `.c`): a mover for a parent ("the orbit is the parent its children are offset"). It turns the children round the parent's pos, evenly spaced, with live FXPLIB maths.
- **`actor_cursor_simple_t` extends `actor_t`** (was `actor_cursor_t`; renamed 1 Jan 2027, without its mouse `status` member, as an animated cursor will come beside it):
  - `pos`, now `bounds.point`, is the hotspot (`dpos` was renamed `hotspot`);
  - its paint override blits at `actor_cursor_simple_corner`, and it owns its two slices;
  - `_load_pbm` was Jeremy's stub, since replaced by `actor_cursor_set_t`.
- **The cursor demo:** a stage with a sway mover (the demo's own `sway_t`), a ring with the orbit, and 5 cursors, hotspots from `CURSORS.POS`, with a line for each step of preparing the assets. **30 frames a second on Jeremy's XT**, just over one retrace a frame. The benchmark runs for many seconds on an XT, which first looked like a crash.
- **Jeremy's calls today:**
  - no base-is-first compile-time checks ("overkill"): removed everywhere;
  - `set_parent` over add and remove;
  - DSALIB's `erase` / `erase_unordered` / chainable `find`.
- **Trello tidied (1 Jan):**
  - cursor, actor_t and timing cards moved to Done;
  - new Done cards for the composite and the update/movers, and one on DSALIB's board;
  - actor_manager_t archived (the composite replaced it);
  - the mover card is now "a glide mover";
  - the card, pack and stack cards were updated to the actor tree.
- **Loose ends:**
  - Tests: Jeremy decided (1 Jan) that for graphics, users will be content with demos; correctness tests are for libraries like FXPLIB. So no test programs for the composite, actor or orbit; the demos show them working.
  - z is unused: painting goes by child order.
  - `gfx_cga.c` got its `@author` header (1 Jan), so the audit is clean for ACTORLIB.
- **Next:** a mouse mover (Todo card "a mouse mover - an actor follows the mouse"). Jeremy decided (1 Jan) the cursor follows the mouse through a mover, not an update override; `actor_cursor_update` is deleted. Then the glide mover and cards.

## Handover (31 Dec 2026): the composite

- **`actor_composite.h` / `.c`: done, under Jeremy's name** (c49a36d, 7e0f205, 0cff465). It's based on his QUESTLIB `quest_composite.h` (github.com/ifknot/QUESTLIB), with the arena dropped: "parent to own children they will self register".
  - **Ftable:** `actor_component_t` starts with a `const actor_component_ftable_t* ftable`, holding only `deinit` for now: the virtual teardown. Each type's deinit releases what it owns, then calls its base's deinit, and never frees.
  - **`actor_component_free`** frees any type: off its parent, `ftable->deinit`, `free`.
  - **A composite's deinit** pops and frees every child, children first, then frees the array.
  - **`_new(parent)` registers the new object; `_init` never does,** so an object on the stack can't end up owned.
  - **`actor_component_set_parent(child, parent)`** replaces add and remove, as Qt's `setParent` (Jeremy's choice):
    - the child goes last, on top, and the others keep their order;
    - the same parent again raises it;
    - NULL leaves it unowned;
    - a loop is asserted.
  - **A compile-time check** makes sure the base is first.
- **Tested only by Claude's scratch program,** in `/private/tmp/claude-501/s/547570858276/scratchpad/comp/t.c`, which isn't in the repo. It covers parent links, ordered removal, moves, raising, unowning, subclass deinits and 5,000 rounds with no leak, counted in free 1 KB blocks. `_fheapchk` gives `_HEAPBADNODE` even after a plain `malloc` and `free` in this build, so it can't be used as a check. A real `src/TEST/test_composite.c` is still to write.
- **DSALIB went from 0.2.5 to 0.4.1 along the way** (all Jeremy's choices):
  - the dynamic array's first capacity is 64;
  - `erase` and `erase_unordered` replace `remove`;
  - `find` returns the index, or `size` if none;
  - find and both erases go through inline helpers in `dsa_bytes.h`, so they chain.
  ACTORLIB vendors 0.4.1, with the minimum at 0.4.0.
- **Next, open:**
  - more ops (draw, update, hit);
  - where z lives: does the tree's order become the drawing order? Discussed, not decided;
  - the cursor card;
  - the 86Box timing card.

## Handover (30 Dec 2026): FXPLIB vendored, demos on FXPLIB

- **DSALIB 0.2.5 is vendored too** (38c3f1f, 31 Dec; first vendored as 0.1.0 in 98cf360, late on 30 Dec): `src/include/DSA/`, `src/lib/DSA.lib`. It's linked in both build modes, checked by `ACTOR_MIN_DSA_VERSION` (0x000205) and listed in the README's dependency table. It has a fixed array, a dynamic array and a ring buffer, one ring type being safe to share with an interrupt handler. `actor_component_array_t` in `actor_composite.h` is declared for the dynamic array's macros, which look for its `at` field from 0.2.5 on (it was `values`), so 0.2.5 is the minimum. Nothing calls the macros yet. Both build modes compile without warnings; the rebuilt `TEST.exe` wasn't run.
- **FXPLIB 0.1.0 is vendored** (`src/include/FXP/`, `src/lib/FXP.lib`). It's linked in both build modes and checked by `ACTOR_MIN_FXP_VERSION` (0x000100). The README's dependency table lists it.
- **The demos use FXPLIB live** (Jeremy, 30 Dec: "use the fxp functions live dont build a table dont worry about making it a circle to the viewer i want to see how fxp performs"):
  - every position is `fxp_part_whole(fxp_mul(r, fxp_cos(a)))`, and the same with `fxp_sin` for y;
  - BAM8 angles, one radius, no aspect correction;
  - `demo_sin.h` is deleted.
  - **The cursor demo** first times 81,920 positions on the BIOS clock, and prints the orbit's frames a second after you leave.
  - **The card circle** prints how long placing and drawing took.
- **DOSBox-X at cycles=max:** 6.7 us a position, 59 frames a second; the circle took 0 ticks (too fast for the 55 ms tick).
- **Next:** the Todo card "ACTORLIB: time the FXPLIB demos on 86Box, then the real XT". The cursor card is still first in Todo.
- **At shutdown, `src/main.c` and `bin/TEST.exe` held Jeremy's uncommitted switch to `demo_circle()`.** I left it uncommitted.
- **Headless runs of the interactive demos:** DOSBox-X's `autotype -w 3 -p 2 enter enter enter enter` in the autoexec, before `TEST.EXE > OUT.TXT`.

## Handover (27 Dec 2026): re-vendor CGALIB 0.2.6

- **Next session: start with the cursor (Jeremy, 27 Dec).** Trello card "ACTORLIB: actor_cursor_t - write the cursor (start here, 28 Dec)", top of Todo, has its state and what's to hand. Jeremy's edits to `src/ACTOR/actor_cursor.c` and `.h` (`_init(cursor, bmp)`, a commented-out `_deinit`) are uncommitted, deliberately. The stubs give two W107s.
- **Open, Jeremy's:** whether ENVLIB gets a bigger bump off 0.0.x (asked at shutdown, not answered); `gfx_` names for the `_init` / `_deinit` calls.
- **Trello, 27 Dec:** the re-vendor card, "mouse pointer bitmap .pbm" and "GFX: load a pbm ... optimise" moved to Done with comments, and a Done card added for the minimum-version fix.

**Done (Claude, at Jeremy's request, 27 Dec, late):** CGALIB 0.2.6 vendored with `vendor.sh CGA` (it wants the short name: `vendor.sh CGALIB` looks for `../CGALIBLIB`), and the README table updated to 0.2.6. Workshop edits: `gfx_cga.c` includes `cga_hi_bmp_rotate.h` and `cga_hi_bmp_transform.h`, `gfx_cga.h` includes `cga_hi_bmp_slice.h`. Builds and links; the only warnings are two W107s from Jeremy's `actor_cursor` stubs (`_new`, `_load_pbm`), which will stop `transfer.sh` until they return. Commit 968b3c6's title said this re-vendor was done, but it only added this handover; the re-vendor itself is the commit after it.
Still Jeremy's: the minimum-version patch check (below) and `gfx_` names for the `_init` / `_deinit` calls. The steps below are kept as the record of the plan.
**Minimum versions fixed globally (Claude, at Jeremy's request, 27 Dec, late):** every `xxx_version.h.in` has `XXX_VERSION_FULL`, `0xMMmmpp` as a long; `XXX_VERSION` (`0xMMmm`) is unchanged. Minimums are written in full and the checks compare `_FULL`; ACTORLIB's CGA minimum is `0x000206` (0.2.6), the rest keep major.minor with patch 0. Patch bumps and releases in dependency order: BIOS 0.9.2, DOS 0.8.6, ENV 0.0.3, MEM 0.6.3, CGA 0.2.7, MOUSE 0.2.1; ACTOR and DSA 0.0.1. Checked: a CGA minimum of 0.2.8 against the vendored 0.2.7 stops the build, 0.2.6 and 0.2.7 compile. The audit flags a repo without `_FULL`, a 4-digit minimum, or a check not comparing `_FULL`; the setup guide's template and step 5 say the same. `transfer.sh` builds in a temporary copy, so run `cmk.sh` in the repo afterwards to regenerate its own `xxx_version.h` and README.md, or the audit flags them.

From the CGALIB session of 27 Dec. Jeremy: re-vendor CGALIB, use its new headers as appropriate, and raise the minimum CGALIB version to 0.2.6.

- **First, CGALIB must be released at 0.2.6.** `vendor.sh` copies a sibling's release from its `lib/` and `include/`, and CGALIB's release was still 0.2.3 on 27 Dec, with source at 0.2.6. Run CGALIB's `transfer.sh` before `vendor.sh CGALIB` here.
- **What changed in CGALIB (0.2.4 to 0.2.6, Jeremy's, 27 Dec):**
  - `cga_hi_bmp_slice.h` (0.2.4): `cga_hi_bmp_slice_t`, `cga_hi_bmp_slice_new` and `_free` moved out of `cga_hi_bmp.h`.
  - `cga_hi_bmp_rotate.h` (0.2.5): `cga_hi_bmp_rotate_right` and `cga_hi_bmp_rotate_right_all` moved out of `cga_hi_bmp.h`.
  - `cga_hi_bmp_transform.h` (0.2.5): `cga_hi_bmp_invert` moved out of `cga_hi_bmp.h`.
  - 0.2.6: `cga_hi_bmp_init(bmp, w, h, block_count)` and `cga_hi_bmp_deinit(bmp)`, for a stack or embedded bitmap (deinit frees the blocks and leaves the struct; never `cga_hi_bmp_free` one from init). `cga_hi_bmp_slice_init(slice, bmp, y, h)`, which needs no release, as a slice owns nothing. `_new` and `_free` are now built on them.
  - The function names and their machine code are unchanged by the moves.
- **Headers to use here:**
  - `GFX/gfx_cga.c` calls `cga_hi_bmp_invert` and `cga_hi_bmp_rotate_right_all`, so it won't compile after the re-vendor until it includes `../include/CGA/HI/cga_hi_bmp_transform.h` and `../include/CGA/HI/cga_hi_bmp_rotate.h`.
  - `GFX/gfx_cga.h` maps `gfx_slice_t`, `gfx_slice_new` and `gfx_slice_free`. It still gets them through `cga_hi_bmp_strip.h`, but should include `../include/CGA/HI/cga_hi_bmp_slice.h` itself.
  - The new `_init` and `_deinit` calls have no `gfx_` names yet; mapping them is Jeremy's call. Slices held by value (e.g. in `look_t` or `actor_cursor_t`) could use `cga_hi_bmp_slice_init` and need no free.
- **Minimum version 0.2.6: the check can't say it yet.** `ACTOR_MIN_CGA_VERSION` is compared with `CGA_VERSION`, which is `(major << 8) | minor`, so it holds 0.2 and no patch: 0.2.3 and 0.2.6 are the same value, 0x0002. To require 0.2.6, `actor_version.c` would also have to test `CGA_VERSION_PATCH` (in `cga_version.h`), for example with an `ACTOR_MIN_CGA_PATCH` of 6. How is Jeremy's decision. The README's Minimum column (`README.md.in`) says 0.2 and would change to 0.2.6 to match.
- After the re-vendor, `vendor.sh` updates the README table's version, then rebuild: the build runs the minimum-version checks.

## Handover (26 Dec 2026)

- **Jeremy's work since 25 Dec:** a mouse cursor in `src/ACTOR/actor_cursor.h` (`actor_cursor_t`: cursor and mask slices, mouse position, offset, INT 33h status; `_new`, `_free`, `_init`, `_update` declared, not written) and `img/CURSORS.PBM` (70c3f0f, bddae0b). Claude noted on 26 Dec that the `mouse_cursor_` names sat in MOUSELIB's `mouse_` namespace; Jeremy had them renamed `actor_cursor_`, header `actor_cursor.h` (26 Dec).
- **`gfx_bmp_load_pbm` (Claude, at Jeremy's request, 26 Dec):** mapped to `cga_hi_bmp_load_pbm(path, block_count)`, listed in `gfx.h` and required by its check. It loads block 0 as stored; inverting and preshifting for blits is a separate step, still to come (Jeremy). Committed by Jeremy with his own changes in the same files (ad8ae08, 26 Dec): the `#define GFX_CGA` removed from `gfx.h`, and the stub removed from `gfx_cga.c`, which is now only an `#include` and has no author header (the audit flags it).
- **clangd:** `.clangd` and `compile_flags.txt` in all eight repos (Claude, at Jeremy's request, 26 Dec), all committed. See the setup guide, section 9.
- **`gfx_bmp_optimise` (Jeremy, 26 Dec, in `GFX/gfx_cga.c`):** inverts block 0 and builds the 7 shifted copies, chaining errors with `goto error` (Jeremy: "the throwing function needs its chain"). `GFX/*.c` is in the TEST sources, not yet in `ACTOR_SOURCES`. The invert line still says `return NULL` where the rest `goto error`, and the file has no author header (the audit's one flag). CGALIB 0.2.3 makes `cga_hi_bmp_new` NULL every block slot, so raising `block_count` before `cga_hi_bmp_alloc_block` is safe; vendored here.
- **PBM art and the demo (26 Dec):** see "PBM art" below. The demo prints "preparing assets, wait...", loads `CARDPACK.PBM` and optimises it, and draws the cards in reverse (last first, each under the next; positions unchanged). `img/` names are in capitals (`CARDPACK.PBM`, `CURSORS.PBM`), a rule now in the audit.
- **Gallery (26 Dec):** README has a `## Gallery` table: the DOSBox-X raw screenshot and the capture video as a 2-colour GIF, in `resources/gallery/`. DOSBox-X saves captures to `~/dosbox/capture`; its raw screenshots here are 640 x 400 (lines doubled), not 640 x 200. VLC and ffmpeg installed for the ZMBV AVIs.
- **LIBFORGE (26 Dec):** the shared files' master copies now live in `cspjst/LIBFORGE` (github.com/cspjst/LIBFORGE); change them there and run `LIBFORGE/sync.sh`.
- **Next session:** DSALIB's ring buffer is still waiting (DSALIB notes, "Start here"), unless Jeremy carries on with the cursor or `gfx_bmp_optimise` here.

## Handover (25 Dec 2026)

- **This session (24–25 Dec) was mostly across all eight repos:** DSALIB founded, the setup guide, audit, transfer and vendor scripts, and the C style guide (signed off by Jeremy, 25 Dec). See the Audit section above.
- **In ACTORLIB:** CGA 0.2.2, BIOS 0.9.1, ENV 0.0.2 and MOUSE 0.2.0 re-vendored from fresh releases. The ACTORLIB Todo list is empty: the four image_ cards are no longer there, and the ring buffer card moved to the DSALIB board.
- **Next session:** Jeremy will start in DSALIB with the ring buffer (DSALIB notes, "Start here").
- **clangd (26 Dec):** `.clangd` passes `-DGFX_CGA` to clangd, as CMake does to wcc, so the `#define GFX_CGA` Jeremy added to `gfx.h` on 25 Dec for Zed's squiggles is no longer needed. While it stays, wcc warns W140 (CMake's `GFX_CGA` is 1, the header's is empty) and a build with no adapter chosen no longer stops. Checked: without the define, clangd reports 0 diagnostics in ACTORLIB with the `.clangd`, and 54 without it.
- `src/main.c` has `test_gfx()` commented out and runs the card demo (Jeremy's change).

## Handover (21 Dec 2026)

- **Done:** CGALIB 0.2.1 vendored, the gfx_ layer for CGA with its test, the card circle demo, and the planning for actors, images and drag and drop.
- **Next session:** the four image_ cards in Todo (`image_handler_t`, single, flip, `image_manager_t`). Their sketches are Claude's proposals; the open questions below are Jeremy's to settle first. Doing is empty.
- **`src/ACTOR/`** is where the actor code goes (Jeremy, 21 Dec). Since the 24 Dec audit it holds `actor_version.h.in` and `.c`, and CMake builds `ACTOR/*.c` as the library code.
- **`gfx_dim_t`, `gfx_rect_t` and `GFX_DIM` (Jeremy, 24 Dec)** map to `cga_dim_t` and `cga_rect_t`, which he added in CGALIB 8c18b92. Claude re-vendored `cga_types.h` from it on 24 Dec. It's the only change since 6cdd3a8, and typedefs only, so CGA.lib is unchanged, and CGALIB is still at version 0.2.1. Checked at compile time with ACTORLIB's flags: dim is 4 bytes, rect is 8, with the point at offset 4, so `.u` is 0xYYYYXXXXHHHHWWWW.
- `bin/TESTGFX.TXT` is a test log, untracked; Jeremy hasn't said whether to keep it in git.

### Drag step and sync choice, from CGALIB

Two CGALIB results from 21 Dec that ACTORLIB must follow:

- **Drag and drop steps x 2, y 1 in mode 6 (decided, Jeremy, 21 Dec).** He watched x 1 y 1 against x 2 y 1 in CGALIB's sync visualiser (`test_hi_sync_visual` in its bin/TEST.exe): "2,1 is much more natural we shall use that in drag and drop".
  - **Why:** a mode 6 pixel is about 2.4 times taller than wide, so 2 across by 1 down is close to a square step. INT 33h's default mickey ratio is 2:1 the same way.
  - **Not decided (Claude's notes, for Jeremy):**
    - If x is always even, only 4 of the 8 preshifts are used, and the card strip could halve from 96,000 to 48,000 bytes, inside one segment. Every position must then be even: drags, drops and snap-backs.
    - The step suits CGA hi's pixel shape. Another adapter's differs, so it may belong in the gfx_ layer as a per-adapter constant.
- **Choose the sync cutoff at run time:** call `cga_sync_can_race()` once, after setting mode 6, with interrupts on (it takes 220 to 275 ms):
  `cutoff = cga_sync_can_race() ? 70 : 0xFFFF;` (race or chase, or always chase), then pass it to `cga_sync_area` each frame.
  - It returns 1 on 86Box, and 0 in DOSBox-X, which raises the retrace bit twice per refresh in mode 6. Both then hold 60 fps synced (Jeremy, 21 Dec: "all good"). Not yet run on the real XT.
  - The 70 is for one 40 x 40 card at 6.3 ms per frame; recompute it for more actors (rule below).
- **CGALIB 0.2.1 vendored (21 Dec, evening):** Claude built CGA.lib from CGALIB 6cdd3a8 with `MAKE_LIB` on, in a scratch copy, and copied the CGA headers over. ACTORLIB links against it, including the new sync and paste_copy calls; not yet run in an emulator from here. This closes the re-vendor items below.

### gfx_ layer (written by Claude at Jeremy's request, 21 Dec, late)
- **Files:** `src/GFX/gfx.h` lists every name with its meaning, picks the adapter, and stops the build if a mapping file misses a name. `src/GFX/gfx_cga.h` maps them to CGALIB and ENVLIB. CMake defines `GFX_CGA`.
- **Everything is a #define of the CGA name**, so there's no run-time cost. `gfx_enter()` returns the old mode, `gfx_leave(old)` restores it.
- **Beyond the card:** `gfx_bmp_free`, for when `gfx_strip_new` fails after `gfx_bmp_load_raw`; and `GFX_SYNC_RACE` (70) and `GFX_SYNC_CHASE` (0xFFFF), as the cutoff is a CGA figure for one 40 x 40 actor; and `gfx_fill_rows(even, odd)`, which is `cga_fill_vram_banks` (Jeremy's suggestion), for a dithered background with no buffer.
- **Left out:** colour (nothing uses it yet) and the drag step (still undecided).
- **Test:** `src/TEST/test_gfx.c` uses only gfx_ names. 15 checks compare the screen byte for byte, including a synced diagonal drag, x 2 y 1. It writes TESTGFX.TXT, and TEST.exe returns the number of failures. All pass in headless DOSBox-X (machine=cga, chase only), and Jeremy confirmed it works on 86Box. `gfx_fill_rows` and the demo came after that run; Jeremy is happy they'll work there too, so no separate run is needed.
- **Demo:** `src/DEMO/demo_circle.c` (Claude, at Jeremy's request) is CGALIB's `test_hi_blit_circle` on gfx_ calls: 52 faces and 6 backs around a circle over grey. The radius comes from the screen size, so it stays round on any 4:3 adapter. Its screen matches CGALIB's byte for byte in headless DOSBox-X. TEST.exe runs it after the checks.

### Target machine (Jeremy, 21 Dec, evening)
- **We'll try to make this work on a standard IBM XT at 4.77 MHz.** Jeremy has seen GEM do it on one.
- The evidence is 86Box, set up as a faithful IBM XT with CGA (Jeremy): 6.3 ms per frame to drag one card, 60 fps synced. A 40-line card holds 60 fps at every height up to about 7.0 ms per frame (111 lines: race needs top >= U - 38, chase bottom <= 224 - U). The drag bench on the real XT is still to run (CGALIB card https://trello.com/c/s7Fn4KDc).

### Actor structs (decided, Jeremy, 21 Dec, evening)
- **z is fundamental to `actor_t`**, not added by `card_t`, so the stage can order actors from different managers together.
- **Extend by struct has-a struct:** the derived struct holds the base by value, as a named first member. Position is a 32-bit packed point (x, y), the `gfx_point_t` of the gfx_ layer. A sketch, not library code; z's type and the card fields are not decided:
  ```c
  typedef struct { gfx_point_t pos; uint8_t z; } actor_t;
  typedef struct { actor_t actor; /* card-only fields, e.g. face index, face up */ } card_t;
  ```
- **What follows from it (Claude):**
  - Upcast with `&card->actor`: type-checked, no code generated (checked with wcc and our flags). Downcast `(card_t*)actor` only where the actor is known to be a card, i.e. in the card manager; it relies on `actor` staying first.
  - An `actor_t*` can't walk a `card_t[]`, as the strides differ. Either the card manager walks its own array and passes `&card->actor` down, or generic code uses an array of `actor_t*`.
  - Open Watcom accepts an unnamed `struct actor;` member (`card->pos` directly), but it's an extension, not C99, and leaves nothing to take the address of. Not used.
- **Still Claude's proposal, not decided:** the `static const` ops table per manager class (overriding), below.

### Image handlers (planning, 21 Dec, evening; card https://trello.com/c/m7ieowlT)
- **Jeremy's idea:** each actor has an `image_handler_t`, with different handlers behind it, made by a factory for each kind: single image (including its x mod 8 shifts), multiple images (animation), and a simpler flip between two images.
- **Claude's sketch, for Jeremy to decide** (full code on the card; compiled in scratch with our flags, not run):
  - `image_handler_t` is an interface in the Java sense: one method, and the caller never knows which kind it has. It is a struct whose first member is the function pointer: `const look_t* (*next)(image_handler_t* self)`. `image_single_t` and `image_animation_t` extend it by has-a; the factories `image_handler_single` and `image_handler_animation` return an `image_handler_t*`, which the actor holds.
  - `look_t` pairs an image slice with its mask slice. Each pair must share a segment, so both come from one strip.
  - A handler picks the image and doesn't draw, so the stage keeps z order, save-unders and the sync window.
  - A slice already carries all 8 preshifted blocks and `cga_hi_blit_draw` picks by x mod 8, so handlers never look at x.
  - Each handler is one allocation and borrows its slices: one free suits every kind, and the slices and strip must outlive it.
  - Single-image handlers can be shared, e.g. one card back; actors sharing an animation run in lockstep.
  - **Flip handler** (card https://trello.com/c/Np0wLxjj; sketch not compiled): `image_flip_t` holds two looks and a `side`; `image_handler_flip(front, back)` makes one and `image_flip()` turns it over. It changes only when told to, where an animation changes on its own ticks. One per card, 21 bytes each (1,092 for 52, plus malloc overhead). This replaces Claude's earlier idea of turning a card by swapping shared handler pointers (636 bytes), where the caller had to know both handlers.
  - `image_flip()` is not in the interface, so the caller needs the `image_flip_t*`.
- **Open for the flip handler:** where face up or down lives (Claude suggests only in the handler's `side`, not also in `card_t`); how card code gets the `image_flip_t*`; keeping the flip handler while a turning-over animation stands in for it.
- **Open:** the names, and whether other kinds of handler (input, movement, collision) follow. If they do, a `static const` table per class costs less per actor than a pointer for each.

### Image manager (planning, 21 Dec, evening; card https://trello.com/c/peb6S7GA)
- **Jeremy's idea:** an `image_manager_t` that abstracts the bitmap strip, and holds and caches images whose bitmap types are specific to the graphics mode and card.
- **Claude's sketch, for Jeremy to decide** (on the card; not compiled): art file -> `image_manager_t` -> `look_t` -> `image_handler_t` -> `actor_t` -> stage.
  - One plain type, no function pointers: the gfx_ layer already hides the adapter at compile time.
  - It holds an `image_set_t` per art file (strip, slices, name). `image_manager_load` loads by name, and `image_set_look(set, cell, mask)` gives a `look_t`.
  - It owns the strips and slices, and everything after it borrows. If adopted, this replaces "strips the stage owns" below and settles who owns the pack's art.
  - Caching means a name loads once and a cell is sliced once. No eviction, as handlers hold pointers into the strips; everything is freed together. The array of sets has a fixed capacity, as callers hold pointers into it.
  - It hides the file type, the adapter's file extension and the preshifts, including any halving to even x only.
- **CARDPACK.CG8 was a plain bitmap, not a strip file** (an 8-byte header, no footer); replaced by CARDPACK.PBM on 26 Dec, see below.
- **PBM art (Jeremy, 26 Dec), to save space on the install disk:** img/CARDPACK.CG8 (96,008 bytes) deleted and replaced by a copy of CGALIB's img/CARDPACK.pbm (12,055 bytes), renamed CARDPACK.PBM: file names in img/ are in capitals, to mark them as DOS files (Jeremy, 26 Dec). The demo and the gfx_ test load it with `gfx_bmp_load_pbm(path, 1)` and then `gfx_bmp_optimise` (Jeremy's, in GFX/gfx_cga.c), which inverts it and builds the 7 shifted copies. Checked (Claude, 26 Dec): simulating invert and rotate_right_all on the PBM gives the CG8's 96,000 bytes of image data exactly, and all 15 gfx_ checks pass with it in headless DOSBox-X. Load time on an XT not measured.

### Drag and drop (planning, 21 Dec, evening)
Cards: `drag_and_drop_manager_t` https://trello.com/c/PHRABgyI, `mover_t` https://trello.com/c/q8QjsyGT, `drop_site_t` https://trello.com/c/iaV7nlGr
- **Jeremy's idea:** a `drag_and_drop_manager_t`, and a mover that returns an actor to its starting position if the drop fails.
- **Decided (Jeremy):**
  - no picking up another card while one is gliding home;
  - what accepts a drop is a `drop_site_t`;
  - one actor is dragged at a time, no runs of cards, "not yet at least";
  - we draw our own mouse pointer, "for speed and freedom";
  - the pointer is an `actor_t` with the top z, and isn't drawn during a drag or a glide home, so only one thing moves each frame.
- **Claude's proposal, for Jeremy to decide:**
  - `mover_t` is concrete and general: it glides an actor from one point to another, so dealing can use it too. Not an interface until there's a second kind.
  - The glide takes a fixed 16 frames: `x = to + (((from - to) * left) >> 4)` in signed ints, then clear bit 0 for even x. It lands on `to` when `left` is 0, if `to` is even.
  - The manager holds the dragged actor, its home position and z, the mouse offset, and the mover. Home z is restored when the glide ends, not when the drop fails.
  - `drop_site_t` is an interface with one method, `accepts(site, actor)`. `card_stack_t` implements it with the game's rules, so the manager never knows about cards.
  - With our own pointer, the INT 33h driver's cursor stays hidden, as it is after a reset, so it can't get into a save-under.

### Backdrop (planning, 21 Dec, evening; card https://trello.com/c/e2XKNbKj)
- **Jeremy's idea:** a `backdrop_manager_t` that manages the background to the stage.
- **Claude's points, for Jeremy to decide:** it's drawn once when a scene starts, and save-unders put it back after that. It's behind everything, so it needs no z and isn't an `actor_t`. Marks for empty card stacks could be part of it.
- **Open:** image, pattern or both; whether to keep a 16,000-byte copy in memory for repairs; whether its image comes from `image_manager_t`.

### Dirty rectangles (for later, Jeremy, 21 Dec, evening; card https://trello.com/c/5Jw4OQSk)
- Jeremy wants to implement them later. The card is in Backlog.
- **What they'd need (Claude):** a copy of the backdrop in memory, each actor's old and new rectangle, and clipping in CGALIB, as nothing in `cga_hi_blit` clips and the blits write only to VRAM.
- **Open:** whether they replace save-unders or only handle what those can't, such as pulling a card from the middle of a fanned stack.

### Relationship diagram (21 Dec, evening)
`resources/actorlib-relationships.svg`, shown in the README's Design section. Claude drew it; dashed lines are proposed, undecided or later. Edit the README in README.md.in too, as CMake regenerates README.md from it. Update the diagram when a type or relationship is decided.

### The cards for the types (21 Dec, evening)
**Order of work (Jeremy, 21 Dec):** the gfx_ layer card is in Done, the four image_ cards are next in Todo, and everything else is in Backlog. The open questions are on each card:
- `actor_t`, interactive elements of a program: https://trello.com/c/jEhwpfhl
- `actor_manager_t`, manages a collection of actors: https://trello.com/c/MyaPdEeB
- `card_t` is_a `actor_t`, a playing card: https://trello.com/c/Dd2uk6d6
- `card_pack_t`, pack of playing cards: https://trello.com/c/oPr6MwLQ
- `card_stack_t`, stack of playing cards on a playing surface: https://trello.com/c/hckH9z8s
- `image_handler_single`, always the same image: https://trello.com/c/6KcOrGnN
- `image_handler_t`, `image_handler_flip` and `image_manager_t`: links in the sections above. The animation handler has no card of its own yet.

Not decided: whether the pack and the stack are actor managers or data that a manager has. The overall design card is in Backlog.

## Handover (20 Dec 2026)

ACTORLIB was created on 20 Dec 2026, in the same layout as MOUSELIB:
- README.md.in (banner, configured to README.md);
- .gitignore and LICENSE, copied from MOUSELIB;
- src/CMakeLists.txt (ACTORLIB 0.0.0, the sibling flags, links CGA, MOUSE, ENV and BIOS), with cmk.sh and bld.sh;
- src/main.c, which prints "ACTORLIB!" (builds; runs in DOSBox-X).

There was no library code at that point. First commit b3349c1; public on GitHub at https://github.com/cspjst/ACTORLIB (created 20 Dec 2026).
- **Vendored (20 Dec):** headers in src/include/{CGA,CGA/HI,CGA/MED,MOUSE,ENV,BIOS}, libs in src/lib/{CGA,MOUSE,ENV,BIOS}.lib.
  - CGA.lib (0.1.9, replaced by 0.2.1 on 21 Dec) and MOUSE.lib (0.2.0) were built by Claude from the current CGALIB and MOUSELIB sources, because CGALIB's bin/CGA.lib predates this week's blit work and MOUSELIB's bin/MOUSE.lib predates d1d89ff.
  - ENV (0.0.2) and BIOS (0.9.1) were copied from CGALIB's vendored copies.
  - CGALIB's and MOUSELIB's copies of env_video_mode.h differ in one include path; ACTORLIB has CGALIB's, which is the one that suits the include/ layout.
- **Art (20 Dec):** img/CARDPACK.CG8, copied from CGALIB img/ (758df58). CGALIB's bin/ copy is legacy; img/ is where the art lives.
- **Graphics layer (decided, Jeremy, 20 Dec, second session):** ACTORLIB's first piece of work is a `gfx_` #define layer, so the actor code never names the adapter and can be built against Hercules or InColor unchanged. The full spec is on the Trello card https://trello.com/c/mx1qEpfA (Done 21 Dec). In short:
  - names: `gfx_` functions, `gfx_*_t` types, `GFX_` constants and macros (nothing in RETROLIB uses gfx_ yet);
  - headers: actor code includes only gfx.h, which includes one mapping file per adapter (gfx_cga.h first), chosen by a build define;
  - it covers the cga_ / cga_hi_ calls the actors use, the types (bmp, strip, slice, point, maybe colour), a save-under size macro (`((w + 7) >> 3) * h` on CGA hi), screen size, a point type with a pack macro, and enter / leave graphics mode.
  - Raised but not taken up: frame rate (CGA 60 Hz, Hercules about 50 Hz), mouse range and the Hercules 40:49h trick, per-adapter art, alignment granularity.
- **CGALIB's changes since the first vendoring (20 Dec, evening; vendored 21 Dec as 0.2.1):**
  - `cga_hi_blit_draw` is now one pass, with `@warn` that mask and image blocks share a segment (slices of one strip do);
  - new `cga_hi_block_paste_copy(buf, p_old, p_new, w, h)` (save-under restore and save in one call);
  - new `cga_sync_row(row)` in cga_sync.h (beam chase);
  - no routine syncs itself.
  
  The drag frame that tested clean at 60 fps: `cga_sync_row(max(y_old, y_new) + h)`, then paste_copy, then draw. That's 6.7 ms per frame in DOSBox-X, with about 10 ms of each 16.7 ms frame free.
  - **How to rebuild:** CGALIB's CMakeLists has `MAKE_LIB` commented out, so its bin/ gets no fresh CGA.lib. Build CGA.lib from CGALIB's sources (wcc and wasm with the sibling flags, then wlib, as on 20 Dec). Copy src/CGA/*.h, HI/*.h and MED/*.h into src/include/CGA/.
  - `cga_sync_area(top, bottom, cutoff)` and `cga_sync_can_race()` are in cga_sync.h too.
  - **The frame that is clean at 60 fps on the 86Box XT (20 Dec, late):** `cga_sync_area(min y, max y + h, 70)`, then paste_copy, then draw, at 6.3 ms per frame. The cutoff depends on the update time. Race is safe while top >= U - 38 and chase while bottom <= 224 - U, for an update U lines long at 63.5 us per line. So recompute it when the stage draws more than one actor per frame. The fixed 70 tears in DOSBox-X; from 21 Dec `cga_sync_can_race` picks the cutoff (see the 21 Dec handover).
  - The budget line below (8.3 ms per actor) is the version 1 figure.

- **The idea (Jeremy):** actors on a stage, from his Java gamebox work. It is not the concurrent actor model, although the design would allow concurrency; that isn't relevant here.
- **Decided (Jeremy, 20 Dec):**
  - a stage type;
  - actors have a z position;
  - actor managers group actors, e.g. a card manager for a pack of cards. Jeremy's starting thought: card_manager has-a actor_manager. (21 Dec: struct has-a struct is the approach, see Actor structs above.)
- **Claude's input (20 Dec, for Jeremy to decide):**
  - **OOP in C:** embed `actor_manager_t` as the first member of `card_manager_t`, so a `card_manager_t*` is an `actor_manager_t*` (inheritance). Behaviour goes through a `static const` ops table per class (overriding). Use has-a pointers for borrowed parts such as the strips. Dispatch at manager level only; per-actor work stays as direct calls. A virtual call is a few dozen clocks in the large model.
  - **z order:** draw in ascending z, restore save-unders in descending z, the exact reverse. A z change means redrawing everything between the old and new place. Use insertion sort for a few, mostly sorted actors, with a fixed tie-break such as insertion order so equal z doesn't flicker.
  - **Ownership:** actors hold slices, borrowed views into strips the stage owns, so strips must outlive slices.
  - **Budget:** CGALIB's drag measures about 8.3 ms per moving 40 x 40 actor on an 86Box XT (60 fps synced, about 8 ms spare). That leaves room for one or two moving actors per 60 fps frame. Still actors aren't redrawn; dirty rectangles are the next step if more move.
- **Building blocks in CGALIB (all working, 20 Dec):** `cga_hi_bmp_strip_t` (.ST8 files), `cga_hi_bmp_strip_slice` / `cga_hi_bmp_slice_t`, `cga_hi_block_copy` / `cga_hi_block_paste` (save-under), `cga_hi_blit_draw` (AND mask, OR image, no sync inside), `cga_sync` (called by the caller as needed). Card art: CARDPACK.CG8, 40 x 40 cells, faces 0..51, mask 53, backs 54..59. See CGALIB `src/BENCH/blit_bench.md`.
- **Not yet decided:**
  - the stage's frame loop;
  - how the mouse feeds drag and drop (MOUSELIB polling);
- **Trello:** board https://trello.com/b/hCMGm98o/actorlib (20 Dec 2026), with the two ACTORLIB cards moved from the CGALIB board.
- **Elsewhere:** the agreement names seven libraries in all copies, with every repo on GitHub (it used to say MOUSELIB lived only locally). `cspjst/CLAUDE.md` lists ACTORLIB.
