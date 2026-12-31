#include "m2c_prelude.h"

typedef struct Action {
    u8 unknown_00[6];
    s8 kind;
    u8 unknown_07[13];
} Action;

typedef struct Actions {
    u8 unknown_00[0xD4];
    Action entries[1];
} Actions;

typedef struct Character {
    u8 unknown_0000[0xBA4];
    s32 level;
    u8 unknown_0BA8[0xEA0];
    s32 forced_level;
    u8 unknown_1A4C[0x2A8];
    u8 *settings;
    Actions *actions;
    u8 unknown_1CFC[0x2E0];
    s8 enabled[0x1C];
    s8 action;
    u8 unknown_1FF9[0x16];
    s8 mode;
} Character;

extern s32 apply_character_animation_distance_delta(f32, Character *, s32);

static inline s32 find_level(Character *character, s32 level)
{
    for (; level > 0; level--) {
        Action *action = &character->actions->entries[level];

        if (character->enabled[level] != 0 &&
            (action->kind == 7 || action->kind == 5 || action->kind == 3 || action->kind == 4))
            break;
    }
    return level;
}

s32 func_001E2690(Character *character)
{
    s32 level = character->level;
    s32 limit;

    if (level <= 0)
        return level;
    if (character->mode == 2)
        level = character->forced_level;
    else if (character->action != -1 && apply_character_animation_distance_delta(1000.0f, character, 2) != 0)
        return level;
    level = find_level(character, level);
    limit = *(s16 *)(character->settings + 0x16);
    if (level < limit)
        level = limit;
    return level < character->level ? level : character->level;
}
