#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_001B6FD0 (.L001B5300). */

M2C_UNK func_001AD910();
M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_word_queue();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern void (*const D_0041FAD0[])();

void func_001B6FD0(u8 *arg0)
{
    s8 *new_var;
    s32 var_v0;
    new_var = arg0;
    if (*((f32 *)(new_var + 0xC60)) <= 10.0f) {
        *((u16 *)(new_var + 0xCB2)) = 1U;
        if (*(new_var + 0x2010) != 0) {
            *((u16 *)(new_var + 0xCB2)) = *((u16 *)(new_var + 0xCB2)) | 0x8000;
        }
        if (*(new_var + 0x2011) != 0) {
            *((u16 *)(new_var + 0xCB2)) = *((u16 *)(new_var + 0xCB2)) | 0x4000;
        }
    } else {
        func_001AD910(arg0 + 0x1360);
    }
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s32 *)(new_var + 0xC64)) != 0) {
        reset_character_animation_word_queue(arg0);
        if (-1 < *((s16 *)(new_var + 0x13A4))) {
            var_v0 = select_character_render_action_callback(arg0);
        } else {
            var_v0 = select_character_render_callback_from_animation_state(arg0);
        }
        *((s32 *)(new_var + 0x1868)) = 1;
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
