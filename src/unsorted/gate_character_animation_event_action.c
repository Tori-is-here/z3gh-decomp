#include "m2c_prelude.h"

typedef struct {
    u8 unknown_00[0xE];
    u8 slot_mask;
    u8 distance;
    u8 unknown_10[0xE];
    s16 type;
    s16 character;
    u8 unknown_22[6];
} Event;

typedef struct {
    s32 action;
    s32 minimum_slot;
    s32 action_class;
} ActionMap;

typedef struct {
    u8 unknown_00[6];
    s8 mode;
} CharacterData;

typedef struct {
    u8 unknown_0000[0xB9C];
    s32 character;
    u8 unknown_0BA0[4];
    s32 slot;
    u8 unknown_0BA8[8];
    CharacterData *data;
    u8 unknown_0BB4[0x1148];
    s32 action;
    u8 unknown_1D00[0x316];
    s8 unknown_2016;
} Character;

typedef struct {
    u8 unknown_0000[0x8984];
    s16 unknown_8984;
} RenderData;

extern const Event g_character_action_metadata_records[];
extern const ActionMap g_character_animation_action_map_004209D0[];
extern RenderData *g_render_data_base;

extern s32 apply_character_animation_distance_delta(Character *character, s32, f32 distance);
extern s32 evaluate_character_resource_selector(Character *character, s32 index);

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

s32 gate_character_animation_event_action(Character *character, s32 index)
{
    const Event *event;
    s32 result;
    s32 type;
    s32 allowed;
    u8 bit;

    if (character->data->mode == 4) {
        return 0;
    }
    event = &g_character_action_metadata_records[index];
    result = evaluate_character_resource_selector(character, index);
    if (result <= 0) {
        goto check_type;
    }
usable:
    type = event->type;
    switch (type) {
    case 1:
        if (event->character != character->character) {
            return 0;
        }
        break;
    case 2:
        if (get_action_class(character) == 1) {
            return 0;
        }
        break;
    case 3:
        if (get_action_class(character) == 2) {
            allowed = 0;
        } else if (character->unknown_2016 != 0) {
            allowed = 0;
        } else {
            allowed = 1;
        }
        if (!allowed) {
            return 0;
        }
        break;
    case 4:
        if (get_action_class(character) == 3) {
            return 0;
        }
        break;
    case 6:
        bit = 1 << character->slot;
        if (result <= 0) {
            goto none;
        }
        if (!(event->slot_mask & bit)) {
            return 0;
        }
        break;
    case 7:
        if (event->character == character->character) {
            return 0;
        }
        break;
    }
    bit = 1 << character->slot;
    if (!(event->slot_mask & bit)) {
        return type != 5;
    }
    if (apply_character_animation_distance_delta(character, 2, event->distance * 100) == 0) {
        return 1;
    }
    return g_render_data_base->unknown_8984 != 0 ? 1 : 2;

check_type:
    if (event->type != 1) {
        return 0;
    }
    goto usable;
none:
    return 0;
}
