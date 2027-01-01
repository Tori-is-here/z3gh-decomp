#include "m2c_prelude.h"

/* Tells whether a character may run a command: first the conditions in the
 * command's flags, then the cost, event or state test that the flags name. */

typedef struct Command {
    u8 unknown_00[8];
    s32 flags;
    u8 unknown_0C[4];
    s16 event;
    s16 cost;
    s16 value;
} Command;

typedef struct MotionEntry {
    s32 flags;
    u8 unknown_04[12];
} MotionEntry;

typedef struct Motion {
    u8 unknown_000[0x1F8];
    MotionEntry entries[32];
    u8 unknown_3F8[4];
    s32 current;
} Motion;

typedef struct Character {
    u8 unknown_0000[0x1360];
    Motion motion;
    u8 unknown_1760[0x8B0];
    s8 is_busy;
    u8 unknown_2011[4];
    s8 is_locked;
} Character;

typedef struct Render {
    u8 unknown_0000[0x8AE8];
    s32 flags;
} Render;

extern Render *g_render_data_base;

extern s32 apply_character_animation_distance_delta(Character *, s32, f32);
extern s32 func_001DE870(Character *);
extern s32 func_001DE880(Character *);
extern s32 func_001E2300(Character *);
extern s32 func_001E2480(Character *);
extern s32 func_001E2620(Character *);
extern s32 func_001E27B0(Character *);
extern s32 test_character_animation_event_condition(Character *, s32, s32);

static inline s32 get_render_flag(s32 flag)
{
    return g_render_data_base != NULL ? g_render_data_base->flags & flag : 0;
}

/* Flags of the character's current motion entry. */
static inline s32 get_motion_flags(Character *character)
{
    Motion *motion = &character->motion;
    s32 index = motion->current;

    return ((Motion *)((index << 4) + (s32)motion))->entries[0].flags;
}

s32 func_001AAAB0(Command *command, Character *character)
{
    s32 flags = command->flags;
    s32 result = 1;

    if ((flags & 0x10) && command->value != func_001DE880(character))
        return 0;
    if ((flags & 0x40) && !func_001E2620(character))
        return 0;
    if ((flags & 0x80) && !func_001E2480(character))
        return 0;
    if ((flags & 0x100) && !func_001E2300(character))
        return 0;
    if ((flags & 0x70000000) && character->is_locked)
        return 0;
    if ((flags & 8) && get_render_flag(0x200))
        return 0;
    if ((flags & 0x800) && !(get_motion_flags(character) & 4))
        return 0;
    if ((flags & 0x1000) && !(command->value & (u8)(1 << func_001DE870(character))))
        return 0;

    switch (flags & 0x407) {
    case 1:
        result = apply_character_animation_distance_delta(character, 2, command->cost);
        break;
    case 2:
        result = test_character_animation_event_condition(character, command->event, 2);
        break;
    case 4:
        result = func_001E27B0(character);
        break;
    case 0x400:
        if (get_render_flag(0x80))
            result = 0;
        else
            result = character->is_busy ? 0 : 1;
        break;
    }
    return result;
}
