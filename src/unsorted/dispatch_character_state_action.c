#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0xCB4];
    s16 unknown_0CB4;
    s16 unknown_0CB6;
    u8 unknown_0CB8[0x1343];
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    s8 unknown_2005;
    s8 unknown_2006;
} Character;

extern void (*const D_0041FAD0[])(Character *);
extern void func_001C1430(Character *, s32);
extern void record_character_animation_status_event(s32, Character *);

static inline void run_action(Character *character, s32 action)
{
    character->unknown_2004 = 1;
    character->unknown_1FFB = 1;
    if (action != 15)
        character->unknown_0CB6 = 0;
    character->unknown_2006 = 0;
    D_0041FAD0[action](character);
    record_character_animation_status_event(1, character);
}

/* Runs the handler of a fighter's new action. */
void dispatch_character_state_action(Character *character, s32 action)
{
    switch (action) {
    case 20:
        func_001C1430(character, 0);
        break;
    case 0:
    case 1:
        character->unknown_0CB4 = 0;
    default:
        run_action(character, action);
        break;
    }
}
