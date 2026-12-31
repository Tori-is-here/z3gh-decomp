#include "m2c_prelude.h"
typedef struct Slot { s16 needs_part; u8 unknown_02[4]; s8 kind; u8 unknown_07[0xD]; } Slot;
typedef struct Model { u8 unknown_00[0xD0]; s32 slot_count; Slot slots[8]; } Model;
typedef struct Motion { u8 unknown_00[0x14]; s16 slot; } Motion;
typedef struct Character { u8 unknown_0000[0x1CF4]; Motion *motion; Model *model; s32 held_code; s32 priority; s8 codes[8]; s8 sides[8]; u8 unknown_1D14[0x2C8]; s8 has_part[8]; u8 unknown_1FE4[0x4C]; } Character;
typedef struct Battle { u8 unknown_0000[0x830]; Character characters[2]; } Battle;
extern Battle *g_render_data_base;
static inline s32 get_other_side(s32 side)
{
    return side < 2 ? 1 - side : 0;
}
void reconcile_character_slot_pair_codes(void)
{
    s8 sides[106];
    Character *first;
    Character *second;
    s32 n;
    Slot *slot;
    Slot *other_slots;
    s32 i;
    s32 j;
    Slot *other;

    if (g_render_data_base->characters[0].priority <= g_render_data_base->characters[1].priority) {
        first = &g_render_data_base->characters[0];
        second = &g_render_data_base->characters[1];
    } else {
        first = &g_render_data_base->characters[1];
        second = &g_render_data_base->characters[0];
    }
    slot = first->model->slots;
    other_slots = second->model->slots;

    for (n = 0; n < 106; n++)
        sides[n] = -1;
    for (i = 0; i < 8; i++, slot++) {
        s32 code = first->codes[i];

        if (slot->needs_part && !first->has_part[i])
            continue;
        if (i >= first->model->slot_count)
            continue;
        if (sides[code] >= 0) {
            first->sides[i] = sides[code];
            continue;
        }
        for (j = 0, other = other_slots; j < 8; j++, other++) {
            s32 other_code = second->codes[j];
            s32 side;
            s32 other_side;

            if (code != other_code)
                continue;
            if (other->needs_part && !second->has_part[j])
                continue;
            if (j >= second->model->slot_count)
                continue;
            if (sides[other_code] >= 0) {
                second->sides[j] = get_other_side(sides[other_code]);
                continue;
            }
            other_side = second->sides[j];
            side = first->sides[i];
            if (side != other_side)
                continue;
            if ((slot->kind != 8 && other->kind == 8) || slot->kind != 8 || other->kind == 8
                || code == first->held_code || code == first->codes[first->motion->slot]
                || (other_code != second->held_code && other_code != second->codes[second->motion->slot]))
                second->sides[j] = get_other_side(other_side);
            else
                first->sides[i] = get_other_side(side);
        }
        sides[code] = first->sides[i];
    }
}
