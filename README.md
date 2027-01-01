```
 █████╗  ██████╗████████╗ ██████╗ ██████╗ ██╗     ██╗██████╗
██╔══██╗██╔════╝╚══██╔══╝██╔═══██╗██╔══██╗██║     ██║██╔══██╗
███████║██║        ██║   ██║   ██║██████╔╝██║     ██║██████╔╝
██╔══██║██║        ██║   ██║   ██║██╔══██╗██║     ██║██╔══██╗
██║  ██║╚██████╗   ██║   ╚██████╔╝██║  ██║███████╗██║██████╔╝
╚═╝  ╚═╝ ╚═════╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝╚══════╝╚═╝╚═════╝
 © Jeremy Simon Thornton 2026 v 0.0.1
```
# ACTORLIB
C99/8086 library for actors on a stage: a tree of masked sprites, where parents own their children, each type paints and updates itself, and shared movers move them.

Part of RETROLIB: C99 and 8086 assembly for the 16-bit IBM PC, XT, AT and clones, built with Open Watcom (large model).

> [!NOTE]
> I write my own code and use Claude for code review, test harnesses and planning; it writes library code only when I ask.
>
> How I work with Claude, and what it may do here: [claude/claude-agreement.md](claude/claude-agreement.md)

## Gallery

| CGA mode 6: 640 x 200, 2 colours |
|:---:|
| ![The card circle being drawn, CGA 640 x 200](resources/gallery/card_circle.gif) |
| Card circle: 52 faces and 6 backs round a grey dither |

## Getting started

[Run the demo, build it, and put your first actor on the screen](docs/getting-started.md).

### [ELI5 - Inheritance in plain C](docs/inheritance-explainer.md)

C has no classes, but here a cursor *is an* actor. How it works, explained with pets.

### [Modules](docs/modules.md)

What is written, and what is planned: a working document.

## Design

Solid boxes are written; dashed boxes and lines are proposed, undecided or for later.

![How ACTORLIB's pieces relate: the actor tree (component, composite, actor), movers and the orbit, the cursor, the proposed stage, cards, image handlers and drag and drop, and the gfx.h layer over CGALIB](resources/actorlib-relationships.svg)

## Dependencies

Vendored, so this repo builds on its own: headers in `src/include/<LIB>/`, libraries in `src/lib/<LIB>.lib`.

| Library | Vendored as | Version | Minimum |
|---|---|---|---|
| [CGALIB](https://github.com/cspjst/CGALIB) | `CGA` | 0.3.0 | 0.3.0 (`ACTOR_MIN_CGA_VERSION`) |
| [MOUSELIB](https://github.com/cspjst/MOUSELIB) | `MOUSE` | 0.2.1 | 0.2.0 (`ACTOR_MIN_MOUSE_VERSION`) |
| [ENVLIB](https://github.com/cspjst/ENVLIB) | `ENV` | 0.0.3 | 0.0.0 (`ACTOR_MIN_ENV_VERSION`) |
| [BIOSLIB](https://github.com/cspjst/BIOSLIB) | `BIOS` | 0.11.0 | 0.11.0 (`ACTOR_MIN_BIOS_VERSION`) |
| [FXPLIB](https://github.com/cspjst/FXPLIB) | `FXP` | 0.1.0 | 0.1.0 (`ACTOR_MIN_FXP_VERSION`) |
| [DSALIB](https://github.com/cspjst/DSALIB) | `DSA` | 0.4.1 | 0.4.0 (`ACTOR_MIN_DSA_VERSION`) |
