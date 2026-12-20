# ACTORLIB historiography

Why ACTORLIB is the way it is: what was considered, what the measurements said, and who decided. Chapters run in date order; times are GMT. Earlier chapters are only changed to correct facts.

ACTORLIB is the stage-and-actors member of RETROLIB, C99 and 8086 asm under Open Watcom, large model, for the IBM PC, XT and clones. It sits on top of CGALIB, and later MOUSELIB, and exists to turn CGALIB's blitter into a stage for games, starting with dragging and dropping playing cards.

---

## 1. Founding: a stage for the cards (20 Dec 2026, about 17:20–17:50)

### 1.1 The problem as it appeared
CGALIB had just reached a working masked, preshifted card drag at 60 fps on an 86Box XT: strip, slice, save-under, AND and OR blit (CGALIB historiography and notes, 20 Dec). The next question was the layer above it. Who owns the sprites, what order are they drawn in, and how do groups of them, such as a pack of cards, get their own behaviour? Jeremy: "next is ACTORLIB a library using the idea of an actor on a stage not the concurrent model though it does enable concurrency not applicable here from my java gamebox work".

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
