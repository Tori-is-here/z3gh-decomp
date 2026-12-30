#include "m2c_prelude.h"

extern u8 *D_00428160;
extern void set_character_animation_state_mode(u8 *, void *);
s32 func_001CF5D0(void *unused, u8 *context)
{
    set_character_animation_state_mode(((u8 **)(D_00428160 + 0x8974))[(*(s32 **)((s32)context + 0x2C))[1]],
                                       (*(s32 **)(context + 0x2C))[0] ? (void *)1 : 0);
    return 1;
}
