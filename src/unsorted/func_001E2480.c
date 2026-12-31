#include "m2c_prelude.h"

typedef struct {
    s32 action;
    s32 minimum_slot;
    s32 action_class;
} ActionMap;

typedef struct {
    u8 unknown_0000[0xBA4];
    s32 slot;
    u8 unknown_0BA8[0x1154];
    s32 action;
    u8 unknown_1D00[0x316];
    s8 unknown_2016;
} Character;

extern const ActionMap g_character_animation_action_map_004209D0[];

static inline s32 get_action_class(Character *character)
{
    s32 slot = character->slot;
    const ActionMap *entry = g_character_animation_action_map_004209D0;
    s32 action = character->action;

    if (slot < 0) {
        entry = g_character_animation_action_map_004209D0;
    }
    while (entry->action != -1) {
        if (action == entry->action && slot >= entry->minimum_slot) {
            return entry->action_class;
        }
        entry++;
    }
    return 0;
}

s32 func_001E2480(Character *character)
{
    if (get_action_class(character) == 2) {
        return 0;
    }
    return !character->unknown_2016;
}
