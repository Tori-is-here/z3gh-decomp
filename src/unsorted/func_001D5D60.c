#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0x1360];
    u8 script[0x44];
    s16 script_index;
    u8 unknown_13A6[0x442];
    f32 health;
    f32 max_health;
    u8 unknown_17F0[0x2DE];
    s16 charge;
    u8 unknown_1AD0[6];
    s16 locked;
    f32 gauge;
    f32 total;
} Character;

typedef struct Task {
    Character *character;
} Task;

extern u8 *g_render_data_base;
extern s16 query_character_script_input_mask(void *, s32);
extern s32 query_character_script_input_range(Character *);

s32 func_001D5D60(Task *task)
{
    u8 *scene = g_render_data_base;
    Character *character = task->character;
    s32 pressed;
    f32 ratio;
    s32 value;
    s32 start;
    s32 i;
    s32 best;

    if (character->script_index > -1)
        pressed = query_character_script_input_mask(character->script, 15);
    else
        pressed = query_character_script_input_range(character);
    character->charge = 0;
    if (character->locked != 0)
        return 0;
    ratio = character->health / character->max_health;
    if (*(Character **)(scene + 0x8974) == character)
        ratio *= 0.5f;
    character->gauge += *(f32 *)(scene + 0x8930) * (2.5f * (1.0f + ratio));
    if (character->gauge > 100.0f)
        character->gauge -= 100.0f;
    if (pressed == 0)
        return 0;
    best = 1;
    start = (s32)character->gauge - 2;
    for (i = 0; i < 4; i++) {
        value = (start + i + 101) % 101;
        if (value > best)
            best = value;
    }
    character->charge = best;
    character->total += best;
    character->gauge = 0.0f;
    return 1;
}
