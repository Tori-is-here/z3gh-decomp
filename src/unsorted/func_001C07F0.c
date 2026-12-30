#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_action_state();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern void (*const D_0041FAD0[])();

void func_001C07F0(u8 *arg0)
{
    s8 *new_var;
    s32 var_v0;
    *(arg0 + 0x2003) = 1;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    new_var = arg0;
    if (*(((s8 *)arg0) + 0x1FF9) != 0 &&
        *((f32 *)(arg0 + 0x44)) - *((f32 *)(*((u8 **)(arg0 + 0xBB4)) + 0xC)) - *((f32 *)(new_var + 0x1848)) <=
            0.0f) {
        *(new_var + 0x1FF9) = 0;
        *((s32 *)(arg0 + 0xB70)) = 0;
        reset_character_animation_action_state(arg0);
        *((s32 *)(arg0 + 0x1868)) = 8;
        set_character_animation_transform(arg0);
        *((s32 *)(new_var + 0xCA4)) = 0;
        *((s32 *)(arg0 + 0xCA8)) = 0x3CA3D70A;
    }
    if (*((s16 *)(arg0 + 0x13A4)) > -1) {
        var_v0 = select_character_render_action_callback(arg0);
    } else {
        var_v0 = select_character_render_callback_from_animation_state(arg0);
    }
    if (var_v0 >= 0 && var_v0 != *((s16 *)(arg0 + 0xCAC))) {
        *((s16 *)(new_var + 0xCB4)) = 0;
        *(arg0 + 0x2004) = 1;
        *(new_var + 0x1FFB) = 1;
        if (var_v0 != 0xF) {
            *((s16 *)(new_var + 0xCB6)) = 0;
        }
        *(new_var + 0x2006) = 0;
        D_0041FAD0[var_v0](arg0);
        record_character_animation_status_event(1, arg0);
    }
}
