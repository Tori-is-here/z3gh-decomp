#include "m2c_prelude.h"

s32 gate_character_animation_event_action(void *, s32 selector);
extern u8 *D_00428160;

s32 func_001C87B0(s32 arg0, s32 selector)
{
    return gate_character_animation_event_action(D_00428160 + arg0 * 0x2030 + 0x830, selector);
}
