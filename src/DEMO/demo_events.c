/**
 * The example in docs/event-explainer.md: keep the two the same. Written by Claude.
 */
#include <stdio.h>
#include <stdlib.h>

#include "demo_events.h"
#include "../ACTOR/actor.h"

#define CARD_WIDTH  40
#define CARD_HEIGHT 40
#define EVENT_DEAL  ACTOR_EVENT_USER        // an event of the game's own

// ---- a card is an actor with a name ----

typedef struct {
    actor_t base;
    const char* name;
} card_t;

static card_t* card_new(actor_composite_t* parent, const char* name, int16_t x, int16_t y) {
    card_t* card = malloc(sizeof(*card));
    if (!card) return NULL;
    actor_init(&card->base, NULL);
    card->base.bounds.dim.w = CARD_WIDTH;
    card->base.bounds.dim.h = CARD_HEIGHT;
    card->name = name;
    actor_move_to(&card->base, x, y);
    actor_set_parent(&card->base, parent);
    return card;
}

// ---- what a card does about events ----

static bool is_on_card(const actor_t* card, gfx_point_t pos) {
    return (uint16_t)(pos.x - card->bounds.point.x) < card->bounds.dim.w      // how far across the card?
        && (uint16_t)(pos.y - card->bounds.point.y) < card->bounds.dim.h;     // and how far down?
}

static bool card_handle(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    card_t* card = (card_t*)actor;
    (void)handler;
    switch (event->type) {
    case ACTOR_EVENT_PRESS:
        if (!is_on_card(actor, event->pos)) return false;       // not me: try the next one
        printf("  %s: that's me!\n", card->name);
        return true;                                            // mine: stop here
    case EVENT_DEAL:
        printf("  %s: here I come\n", card->name);
        return false;                                           // heard it, and so can the others
    }
    return false;
}

static const actor_event_handler_t CARD_HANDLER = { card_handle };

// ---- a pause: the table takes everything, so the cards hear nothing ----

static bool paused_handle(const actor_event_handler_t* handler, actor_t* actor, const actor_event_t* event) {
    (void)handler;
    (void)actor;
    (void)event;
    printf("  the game is paused\n");
    return true;
}

static const actor_event_handler_t PAUSED_HANDLER = { paused_handle };

// ---- and send some ----

static void click(actor_t* root, uint16_t x, uint16_t y) {
    actor_event_t event = { ACTOR_EVENT_PRESS, ACTOR_BUTTON_LEFT };
    event.pos.x = x;
    event.pos.y = y;
    printf("click at %u, %u\n", x, y);
    if (!actor_send_event(root, &event)) printf("  nobody wanted it\n");
}

void demo_events() {
    static const actor_event_t DEAL = { EVENT_DEAL };
    actor_t* table = actor_new(NULL);
    if (!table) return;
    card_t* ace = card_new((actor_composite_t*)table, "Ace", 100, 50);
    card_t* king = card_new((actor_composite_t*)table, "King", 120, 50);     // half over the Ace
    if (ace && king) {
        actor_set_event_handler(&ace->base, &CARD_HANDLER);
        actor_set_event_handler(&king->base, &CARD_HANDLER);

        printf("deal\n");
        actor_send_event(table, &DEAL);

        click(table, 105, 60);          // only the Ace is here
        click(table, 125, 60);          // both are, and the King is on top
        click(table, 300, 60);          // neither is

        actor_set_event_handler(table, &PAUSED_HANDLER);
        click(table, 105, 60);
        actor_set_event_handler(table, NULL);
        click(table, 105, 60);
    }
    actor_free(table);
}
