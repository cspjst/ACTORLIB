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
C99/8086 library for actors on a stage: z-ordered, masked sprites with save-under, managed in groups.

Part of RETROLIB: C99 and 8086 assembly for the 16-bit IBM PC, XT, AT and clones, built with Open Watcom (large model).

> [!NOTE]
> I write my own code and use Claude for code review, test harnesses and planning; it writes library code only when I ask.
>
> How I work with Claude, and what it may do here: [claude/claude-agreement.md](claude/claude-agreement.md)

## Design

Solid boxes are written; dashed boxes and lines are proposed, undecided or for later.

![How ACTORLIB's pieces relate: the actor tree (component, composite, actor), movers and the orbit, the cursor, the proposed stage, cards, image handlers and drag and drop, and the gfx.h layer over CGALIB](resources/actorlib-relationships.svg)

## Gallery

| | |
|:---:|:---:|
| ![The card circle: 52 faces and 6 backs round a grey dither, CGA 640 x 200](resources/gallery/card_circle.png) | ![The card circle being drawn, from DOSBox-X](resources/gallery/card_circle.gif) |
| The card circle demo (DOSBox-X raw screenshot) | Drawing it (DOSBox-X video, as a GIF) |

## Dependencies

Vendored, so this repo builds on its own: headers in `src/include/<LIB>/`, libraries in `src/lib/<LIB>.lib`.

| Library | Vendored as | Version | Minimum |
|---|---|---|---|
| [CGALIB](https://github.com/cspjst/CGALIB) | `CGA` | 0.2.7 | 0.2.6 (`ACTOR_MIN_CGA_VERSION`) |
| [MOUSELIB](https://github.com/cspjst/MOUSELIB) | `MOUSE` | 0.2.1 | 0.2.0 (`ACTOR_MIN_MOUSE_VERSION`) |
| [ENVLIB](https://github.com/cspjst/ENVLIB) | `ENV` | 0.0.3 | 0.0.0 (`ACTOR_MIN_ENV_VERSION`) |
| [BIOSLIB](https://github.com/cspjst/BIOSLIB) | `BIOS` | 0.9.2 | 0.9.0 (`ACTOR_MIN_BIOS_VERSION`) |
| [FXPLIB](https://github.com/cspjst/FXPLIB) | `FXP` | 0.1.0 | 0.1.0 (`ACTOR_MIN_FXP_VERSION`) |
| [DSALIB](https://github.com/cspjst/DSALIB) | `DSA` | 0.4.1 | 0.4.0 (`ACTOR_MIN_DSA_VERSION`) |
