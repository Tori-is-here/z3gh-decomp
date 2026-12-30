#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of update_character_render_slot_animation_state (.L001BD8E0). */

M2C_UNK func_001AD910();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern void (*const D_0041FAD0[])();

void update_character_render_slot_animation_state(u8 *arg0)
{
    s8 *new_var;
    s32 var_v0;
    if (*((f32 *)(arg0 + 0xC60)) <= 10.0f) {
        new_var = arg0;
        *((u16 *)(new_var + 0xCB2)) = 1U;
        if (*(new_var + 0x2010) != 0) {
            *((u16 *)(new_var + 0xCB2)) = *((u16 *)(new_var + 0xCB2)) | 0x8000;
        }
        if (*(((s8 *)arg0) + 0x2011) != 0) {
            *((u16 *)(arg0 + 0xCB2)) = *((u16 *)(arg0 + 0xCB2)) | 0x4000;
        }
    } else {
        func_001AD910(arg0 + 0x1360);
    }
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s32 *)(arg0 + 0xC64)) != 0) {
        new_var = arg0;
        *((s32 *)(arg0 + 0x1868)) = 1;
        if (*(new_var + 0x1FF9) != 0 && *((f32 *)(new_var + 0x44)) -
                                                *((f32 *)(*((u8 **)(new_var + 0xBB4)) + 0xC)) -
                                                *((f32 *)(new_var + 0x1848)) <=
                                            0.0f) {
            *(new_var + 0x1FF9) = 0;
            *((s32 *)(new_var + 0x1868)) = *((s32 *)(new_var + 0x1868)) | 8;
            *((f32 *)(new_var + 0xCA4)) = 0.0f;
            *((s32 *)(new_var + 0xCA8)) = 0x3DCCCCCD;
        }
        if (*((s16 *)(new_var + 0x13A4)) + 1 - 1 > -1) {
            var_v0 = select_character_render_action_callback(arg0);
        } else {
            var_v0 = select_character_render_callback_from_animation_state(arg0);
        }
        set_character_animation_transform(arg0);
        if (var_v0 == 0) {
            *((s16 *)(new_var + 0xCB4)) = 1;
        } else {
            *((s16 *)(new_var + 0xCB4)) = 0;
        }
        *(new_var + 0x2004) = 1;
        *(new_var + 0x1FFB) = 1;
        if (var_v0 != 0xF) {
            *((s16 *)(new_var + 0xCB6)) = 0;
        }
        *(new_var + 0x2006) = 0;
        D_0041FAD0[var_v0](arg0);
        record_character_animation_status_event(1, arg0);
    }
}
