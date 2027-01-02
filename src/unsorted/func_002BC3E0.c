#include "m2c_prelude.h"

typedef struct Deck {
    s32 count;
    s32 ids[7];
} Deck;

typedef struct Action {
    u8 unknown_00[8];
    u8 cost;
    u8 unknown_09[0x1F];
} Action;

typedef struct Side {
    u8 unknown_00[0x0C];
    s32 phase;
    u8 unknown_10[4];
    s32 owner;
    u8 unknown_18[8];
    s32 total_cost;
    u8 unknown_24[0x0C];
    s32 added[35];
    Deck deck;
    u8 unknown_DC[0xF0];
} Side;

extern u8 *g_mode_reset_word_004284C8;
extern Action g_character_action_metadata_records[];

extern void *memcpy(void *, const void *, u32);

static inline Side *get_side(s32 number)
{
    return (Side *)(g_mode_reset_word_004284C8 + (number >> 1) * sizeof(Side) + 0x44);
}

static inline void compact_deck(Deck *deck)
{
    s32 i;
    s32 count;

    i = 0;
    count = 0;
    for (; i < 7; i++) {
        if (deck->ids[i] > 0 && deck->ids[i] < 0x253) {
            deck->ids[count] = deck->ids[i];
            count++;
        } else {
            deck->ids[i] = -1;
        }
    }
    deck->count = count;
}

static inline s32 get_total_cost(void *data)
{
    Deck *deck = data;
    s32 total = 0;
    s32 i;

    for (i = 0; i < deck->count; i++) {
        if (i > deck->count)
            break;
        total += g_character_action_metadata_records[deck->ids[i]].cost & 7;
    }
    return total;
}

/* The third argument is not read: the original uses it as a variable for the list of added actions. */
void func_002BC3E0(s32 number, Deck *source, s32 *list, s32 owner)
{
    Side *side;

    side = get_side(number);
    switch (side->phase) {
    case 0:
        side->phase = 2;
        break;
    case 2:
        break;
    case 1:
        side->phase = 3;
        break;
    default:
        side->phase = 3;
        break;
    }
    {
        s32 added[7] = {-1, -1, -1, -1, -1, -1, -1};
        s32 i;
        s32 new_owner = owner;
        Deck deck;
        s32 *ids;

        list = added;
        memcpy(&deck, source, sizeof(deck));
        for (i = 0; i < deck.count; i++) {
            if (deck.ids[i] & 0xFFFFF000) {
                deck.ids[i] = deck.ids[i] & 0xFFF;
                list[i] = deck.ids[i];
            }
        }
        memcpy(&side->deck, &deck, sizeof(deck));
        compact_deck(&side->deck);
        side->total_cost = get_total_cost(&side->deck);
        if (side->total_cost < 7)
            side->total_cost += 1;

        ids = list;
        side->added[0] = -1;
        if (ids != NULL) {
            i = 0;
            while (*ids > 0) {
                s32 id = *ids;

                side->added[i] = id;
                ids++;
                i++;
            }
            side->added[i] = -1;
        }
        side->owner = new_owner;
    }
}
