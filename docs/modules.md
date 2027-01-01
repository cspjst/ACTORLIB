# ACTORLIB's modules

> **This is a working document.** It lists what is written and what is planned, and it changes as ACTORLIB does. Names and ideas for anything not yet written may change, or be dropped.

- **Written**: in the library now. The link goes to its header, which explains how to use it.
- **Next**: the next to be written.
- **Planned**: an idea with its design still open.

| Module | Status | What it is |
|---|---|---|
| [`actor_component_t`](../src/ACTOR/actor_composite.h) | **Written** | anything that can be in the ownership tree |
| [`actor_composite_t`](../src/ACTOR/actor_composite.h) | **Written** | a component that has children, and owns them |
| [`actor_constrainer_t`](../src/ACTOR/actor_constrainer.h) | **Written** | interface: where an actor may go |
| &nbsp;&nbsp;- `actor_constrainer_stop_t` | **Written** | stops at the edges of a rectangle |
| &nbsp;&nbsp;- bounce | Planned | turns back at the edges |
| &nbsp;&nbsp;- step | Planned | keeps to every second pixel, say, for dragging cards |
| &nbsp;&nbsp;- wrap | Planned | off one side and on at the other |
| [`actor_cursor_set_t`](../src/ACTOR/actor_cursor_set.h) | **Written** | the art for cursors: images, masks and hotspots, loaded together |
| [`actor_cursor_simple_t`](../src/ACTOR/actor_cursor_simple.h) | **Written** | a cursor with one masked image and its hotspot |
| [`actor_cursor_stateful_t`](../src/ACTOR/actor_cursor_stateful.h) | **Written** | a cursor that shows whether it is released, clicked or busy |
| `actor_draggable_t` | **Next** | an actor that the cursor can pick up and put down |
| [`actor_event_handler_t`](../src/ACTOR/actor.h) | **Written** | interface: what an actor does when something happens to it, such as a click |
| [`actor_event_key_t`](../src/ACTOR/actor_event_key.h) | **Written** | a key, such as Space, does the work of a mouse button |
| [`actor_event_mouse_send`](../src/ACTOR/actor_event_mouse.h) | **Written** | the mouse buttons send presses and releases to the actors |
| [`actor_mover_t`](../src/ACTOR/actor.h) | **Written** | interface: how an actor moves |
| &nbsp;&nbsp;- [`actor_orbit_t`](../src/ACTOR/actor_orbit.h) | **Written** | turns an actor's children round it |
| &nbsp;&nbsp;- glide mover | Planned | glides an actor from one point to another |
| &nbsp;&nbsp;- [`actor_mover_mouse_t`](../src/ACTOR/actor_mover_mouse.h) | **Written** | an actor, the cursor, follows the mouse |
| &nbsp;&nbsp;- [`actor_mover_keyboard_t`](../src/ACTOR/actor_mover_keyboard.h) | **Written** | the arrow keys move an actor, such as the cursor when there is no mouse |
| &nbsp;&nbsp;- `newtonian_mover` | Planned | moves an actor by velocity and acceleration, such as gravity |
| [`actor_t`](../src/ACTOR/actor.h) | **Written** | one thing on the stage |
| `backdrop_manager_t` | Planned | what is behind every actor |
| `card_pack_t` | Planned | a pack of playing cards |
| `card_stack_t` | Planned | a stack of cards on the playing surface |
| `card_t` | **Next** | a playing card, with a face and a back: a draggable actor |
| clock | Planned | gives out regular pulses, and checks the pace, so faster machines don't run too fast |
| `clock_watcher` | Planned | interface: does something with the clock's pulses |
| &nbsp;&nbsp;- alarm | Planned | goes off at a set time |
| &nbsp;&nbsp;- blinker | Planned | switches something on and off |
| &nbsp;&nbsp;- countdown | Planned | counts down to nothing |
| &nbsp;&nbsp;- stopwatch | Planned | counts up from nothing |
| &nbsp;&nbsp;- time of day | Planned | keeps the time |
| `collision_detector` | Planned | interface: do two actors touch? |
| &nbsp;&nbsp;- bounding box | Planned | compares the boxes round them |
| `dice_t` | Planned | a many sided die, which tells its observers what it rolled |
| `dirty_rectangle_manager` | Planned | redraws only what changed |
| `drag_and_drop_manager_t` | **Next** | drags an actor with the mouse, and drops it |
| `drop_site_t` | Planned | accepts or refuses a dropped actor |
| `event_publisher_t` | Planned | tells its watchers when something happens |
| `event_watcher_t` | Planned | interface: hears about events, such as mouse up and down, or the app's own |
| `image_handler_t` | Planned | interface: chooses the image an actor shows |
| &nbsp;&nbsp;- `image_handler_flip` | Planned | two images, flipped on demand |
| &nbsp;&nbsp;- `image_handler_single` | Planned | always the same image |
| `image_manager_t` | **Next** | owns the images, and lends them to the actors |
| label | Planned | an actor that shows text |
| `newtonian_collider` | Planned | holds a collision detector, and makes actors that touch bounce off each other |
| `stage_t` | Planned | the core of a game or app |

An *interface* is a struct with a function in it, which other types extend: see [Inheritance in plain C](inheritance-explainer.md).
