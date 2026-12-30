#include "m2c_prelude.h"
#include "character_animation_action_abi.h"

M2C_UNK func_001AD910();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern void (*const D_0041FAD0[])();

void func_001B5170(u8 *arg0)
{
    s8 *new_var2;
    s32 var_v0;
    int new_var4;
    s8 *new_var;
    new_var2 = arg0;
    new_var = arg0;
    if (*((f32 *)(new_var + 0xC60)) <= 10.0f) {
        *((u16 *)(arg0 + 0xCB2)) = 1U;
        if (*(new_var + 0x2010) != 0) {
            *((u16 *)(arg0 + 0xCB2)) = *((u16 *)(new_var2 + 0xCB2)) | 0x8000;
        }
        if (*(((s8 *)arg0) + 0x2011) != 0) {
            *((u16 *)(arg0 + 0xCB2)) = (new_var4 = *((u16 *)(new_var + 0xCB2)) | 0x4000);
        }
    } else {
        func_001AD910(arg0 + 0x1360);
    }
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s32 *)(new_var + 0xC64)) != 0) {
        *((s32 *)(new_var2 + 0x1868)) = 1;
        if (*(((s8 *)arg0) + 0x1FF9) != 0 && *((f32 *)(new_var + 0x44)) -
                                                     *((f32 *)(*((u8 **)(arg0 + 0xBB4)) + 0xC)) -
                                                     *((f32 *)(new_var + 0x1848)) <=
                                                 0.0f) {
            *(new_var + 0x1FF9) = 0;
            *((s32 *)(arg0 + 0x1868)) = *((s32 *)(arg0 + 0x1868)) | 8;
            *((s32 *)(new_var + 0xCA4)) = 0x3F000000;
            *((s32 *)(new_var + 0xCA8)) = 0x3E4CCCCD;
        }
        set_character_animation_transform(arg0);
        if (*((s16 *)(new_var + 0x13A4)) > -1) {
            var_v0 = select_character_render_action_callback(arg0);
        } else {
            var_v0 = select_character_render_callback_from_animation_state(arg0);
        }
        if (var_v0 == 0) {
            *((s16 *)(new_var + 0xCB4)) = 1;
        } else {
            *((s16 *)(new_var + 0xCB4)) = 0;
        }
        *(arg0 + 0x2004) = 1;
        *(arg0 + 0x1FFB) = 1;
        if (var_v0 != 0xF) {
            *((s16 *)(new_var + 0xCB6)) = 0;
        }
        *(new_var + 0x2006) = 0;
        D_0041FAD0[var_v0](arg0);
        record_character_animation_status_event(1, arg0);
        func_001DE180(arg0, 0);
    }
}
