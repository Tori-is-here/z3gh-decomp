#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
extern void (*const D_0041FAD0[])();

void func_001B6AF0(void *arg0)
{
    s8 *new_var;
    s32 var_v0;
    s8 *new_var4;
    s8 *new_var2;
    s8 *new_var3;
    new_var2 = arg0;
    new_var = arg0;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    new_var3 = arg0;
    if (!(*((f32 *)(((s8 *)arg0) + 0xCB8)) <= 5.0f)) {
        *((u16 *)(((s8 *)arg0) + 0xCB2)) = 1U;
        if (*(new_var + 0x2010) != 0) {
            *((u16 *)(new_var + 0xCB2)) = (var_v0 = *((u16 *)(new_var + 0xCB2))) | 0x8000;
        }
        if (*(new_var3 + 0x2011) != 0) {
            var_v0 = *((u16 *)(new_var3 + 0xCB2));
            *((u16 *)(new_var2 + 0xCB2)) = var_v0 | 0x4000;
        }
    }
    if (*((s32 *)(new_var3 + 0xC64)) != 0) {
        *((s16 *)(new_var + 0xCB4)) = 1;
        *(new_var3 + 0x2004) = 1;
        *(new_var + 0x1FFB) = 1;
        *((s16 *)(new_var3 + 0xCB6)) = 0;
        *(new_var + 0x2006) = 0;
        D_0041FAD0[0](arg0);
        record_character_animation_status_event(1, arg0);
    } else {
        if (*((s16 *)(new_var3 + 0x13A4)) > -1) {
            var_v0 = select_character_render_action_callback(arg0);
        } else {
            var_v0 = select_character_render_callback_from_animation_state(arg0);
        }
        if (((u32)(var_v0 - 5)) <= 3) {
            *((s16 *)(new_var + 0xCB4)) = 0;
            *(new_var + 0x2004) = 1;
            new_var4 = new_var3 + 0x1FFB;
            *new_var4 = 1;
            if (var_v0 != 0xF) {
                *((s16 *)(new_var + 0xCB6)) = 0;
            }
            *(new_var + 0x2006) = 0;
            D_0041FAD0[var_v0](arg0);
            record_character_animation_status_event(1, arg0);
        }
    }
}
