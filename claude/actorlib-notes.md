# ACTORLIB notes

Owner: Jeremy; Claude keeps it current at the end of each session. Read `claude/claude-agreement.md` first.

## Handover (21 Dec 2026): drag step and sync choice, from CGALIB

No ACTORLIB code changed. Two CGALIB results from 21 Dec that ACTORLIB must follow; the 20 Dec handover below still holds, including its "Next session" line.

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

## Handover (20 Dec 2026)

ACTORLIB was created on 20 Dec 2026, in the same layout as MOUSELIB:
- README.md.in (banner, configured to README.md);
- .gitignore and LICENSE, copied from MOUSELIB;
- src/CMakeLists.txt (ACTORLIB 0.0.0, the sibling flags, links CGA, MOUSE, ENV and BIOS), with cmk.sh and bld.sh;
- src/main.c, which prints "ACTORLIB!" (builds; runs in DOSBox-X).

There's no library code yet. First commit b3349c1; public on GitHub at https://github.com/cspjst/ACTORLIB (created 20 Dec 2026).
- **Vendored (20 Dec):** headers in src/include/{CGA,CGA/HI,CGA/MED,MOUSE,ENV,BIOS}, libs in src/lib/{CGA,MOUSE,ENV,BIOS}.lib.
  - CGA.lib (0.1.9, replaced by 0.2.1 on 21 Dec) and MOUSE.lib (0.2.0) were built by Claude from the current CGALIB and MOUSELIB sources, because CGALIB's bin/CGA.lib predates this week's blit work and MOUSELIB's bin/MOUSE.lib predates d1d89ff.
  - ENV (0.0.2) and BIOS (0.9.1) were copied from CGALIB's vendored copies.
  - CGALIB's and MOUSELIB's copies of env_video_mode.h differ in one include path; ACTORLIB has CGALIB's, which is the one that suits the include/ layout.
- **Art (20 Dec):** img/CARDPACK.CG8, copied from CGALIB img/ (758df58). CGALIB's bin/ copy is legacy; img/ is where the art lives.
- **Graphics layer (decided, Jeremy, 20 Dec, second session):** ACTORLIB's first piece of work is a `gfx_` #define layer, so the actor code never names the adapter and can be built against Hercules or InColor unchanged. The full spec is on the Trello card https://trello.com/c/mx1qEpfA (Todo, HIGH). In short:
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
- **Next session:** Jeremy writes gfx.h and gfx_cga.h from the card, then sets the stage and actor API from the design below.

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
