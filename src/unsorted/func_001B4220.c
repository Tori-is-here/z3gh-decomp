#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern void (*const D_0041FAD0[])();

void func_001B4220(u8 *arg0)
{
    s8 *new_var2;
    s8 *new_var;
    s32 var_v0;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s32 *)(arg0 + 0xC64)) != 0) {
        new_var = arg0;
        new_var2 = arg0;
        var_v0 = 1;
        *((s32 *)(new_var2 + 0x1868)) = var_v0;
        if (*(((s8 *)arg0) + 0x1FF9) != 0 && *((f32 *)(arg0 + 0x44)) -
                                                     *((f32 *)(*((u8 **)(new_var2 + 0xBB4)) + 0xC)) -
                                                     *((f32 *)(new_var2 + 0x1848)) <=
                                                 0.0f) {
            *(new_var + 0x1FF9) = 0;
            *((s32 *)(arg0 + 0x1868)) = *((s32 *)(new_var2 + 0x1868)) | 8;
            *((f32 *)(arg0 + 0xCA4)) = 0.0f;
            *((s32 *)(arg0 + 0xCA8)) = 0x3DCCCCCD;
        }
        if (*((s16 *)(new_var2 + 0x13A4)) + var_v0 + 1 - 1 - 1 > var_v0 - 1 - 1) {
            var_v0 = select_character_render_action_callback(arg0);
        } else {
            var_v0 = select_character_render_callback_from_animation_state(arg0);
        }
        set_character_animation_transform(arg0);
        if (var_v0 == 0) {
            *((s16 *)(arg0 + 0xCB4)) = 1;
        } else {
            *((s16 *)(new_var2 + 0xCB4)) = 0;
        }
        *(new_var2 + 0x2004) = 1;
        new_var = new_var2 + 0x1FFB;
        *new_var = 1;
        if (var_v0 != 0xF) {
            *((s16 *)(arg0 + 0xCB6)) = 0;
        }
        *(new_var2 + 0x2006) = 0;
        D_0041FAD0[var_v0](arg0);
        record_character_animation_status_event(1, arg0);
    }
}
