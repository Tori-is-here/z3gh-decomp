#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Character {
    u8 unknown_0000[0x40];
    f32 offset[4];
    u8 unknown_0050[0x80];
    f32 velocity[4];
    u8 unknown_00E0[0x20];
    f32 origin[4];
    f32 direction[4];
    u8 unknown_0120[0x530];
    f32 position[4];
    u8 unknown_0660[0x510];
    s32 action;
    u8 unknown_0B74[0x130];
    f32 unknown_0CA4;
    f32 unknown_0CA8;
    s16 state;
    s16 previous_state;
    s16 repeat;
    u16 buttons;
    s16 flipped;
    s16 unknown_0CB6;
    s32 unknown_0CB8;
    u8 unknown_0CBC[0xAE8];
    s32 angle;
    u8 unknown_17A8[0x854];
    s8 unknown_1FFC;
    s8 unknown_1FFD;
    u8 unknown_1FFE[5];
    s8 unknown_2003;
    u8 unknown_2004[0xC];
    s8 unknown_2010;
    s8 unknown_2011;
} Character;

extern f32 atan2f(f32, f32);
extern void apply_character_animation_constraint_transform(Character *, s32);
extern void reset_character_animation_action_state(Character *);
extern void func_001AA3A0(s32, s32);

static inline void set_state(Character *character, s32 state)
{
    character->previous_state = character->state;
    character->state = state;
    if (character->previous_state == character->state)
        character->repeat++;
    else
        character->repeat = 0;
}

static inline void set_buttons(Character *character)
{
    switch (character->state) {
    case 0:
        character->buttons = 1;
        break;
    case 1:
        character->buttons = 2;
        break;
    case 4:
        character->buttons = 4;
        break;
    case 5:
        character->buttons = 8;
        break;
    case 6:
        character->buttons = 0x10;
        break;
    case 7:
    case 8:
        character->buttons = 0x20;
        break;
    case 9:
        character->buttons = 0x40;
        break;
    case 11:
        character->buttons = 0x80;
        break;
    default:
        character->buttons = 0;
        break;
    }
    if (character->unknown_2010 != 0)
        character->buttons |= 0x8000;
    if (character->unknown_2011 != 0)
        character->buttons |= 0x4000;
}

void func_001B7C20(Character *character)
{
    s32 action;

    set_state(character, 33);
    set_buttons(character);
    character->angle =
        (s32)(65536.0f * (atan2f(character->direction[0], character->direction[2]) / 6.2831855f));
    if (character->flipped != 0)
        character->angle = (character->angle + 0x7FFF + 1) & 0xFFFF;
    vu_add(character->offset, character->offset, character->origin);
    vu_subtract(character->offset, character->offset, character->position);
    apply_character_animation_constraint_transform(character, -1);
    vu_copy(character->origin, character->offset);
    character->action = character->flipped != 0 ? 0x86 : 0x90;
    reset_character_animation_action_state(character);
    character->unknown_0CA8 = 0.0f;
    character->unknown_0CA4 = 1.0f;
    character->unknown_0CB8 = 0;
    character->unknown_2003 = 0;
    character->unknown_1FFD = 0;
    vu_clear(character->velocity);
    character->unknown_1FFC = 1;
    func_001AA3A0(2, 0);
}
