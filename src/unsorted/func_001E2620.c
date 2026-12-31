#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xBA4];
    s32 level;
    u8 unknown_0BA8[0x1154];
    s32 character;
} Actor;

typedef struct Entry {
    s32 character;
    s32 level;
    s32 kind;
} Entry;

extern Entry g_character_animation_action_map_004209D0[];

static inline s32 get_kind(s32 character, s32 level)
{
    Entry *entry = g_character_animation_action_map_004209D0;

    if (level < 0)
        entry = g_character_animation_action_map_004209D0;
    while (entry->character != -1) {
        if (character == entry->character && level >= entry->level)
            return entry->kind;
        entry++;
    }
    return 0;
}

s32 func_001E2620(Actor *actor)
{
    if (get_kind(actor->character, actor->level) == 1 ? 1 : 0)
        return 0;
    return 1;
}
