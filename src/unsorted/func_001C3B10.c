#include "m2c_prelude.h"

typedef struct {
    s16 kind;
    s16 angle;
} InputEntry;

typedef struct {
    u8 unknown_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
    s32 distance;
    s32 unknown_54;
    s32 current;
    u8 unknown_5C[8];
    InputEntry entries[1];
} InputState;

typedef struct {
    u8 unknown_0000[0x1360];
    InputState input;
    u8 unknown_13C8[0x928];
    s32 unknown_1CF0;
} Character;

static inline s32 get_magnitude(s32 value)
{
    return value < 0 ? -value : value;
}

s32 func_001C3B10(Character *character)
{
    InputState *input = &character->input;
    InputEntry *entries = input->entries;
    InputEntry *entry;
    s32 is_negative = !(character->unknown_1CF0 >= 0);

    if (character->input.unknown_48 >= 0) {
        return 0;
    }
    if (input->unknown_4C >= 0) {
        return 0;
    }
    if (is_negative && input->unknown_54 >= 0) {
        return 0;
    }
    if (input->distance == 0) {
        return 0;
    }
    if (input->distance < -5) {
        return 0;
    }
    if (input->distance <= 10) {
        entry = &entries[input->current];
        if (entry->kind == 1) {
            if (get_magnitude(entry->angle) > 15) {
                return 0;
            }
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
