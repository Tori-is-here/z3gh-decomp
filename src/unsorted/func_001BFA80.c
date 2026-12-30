#include "m2c_prelude.h"

void func_001AD910(void *);
void advance_character_frame_state_with_unit_scale(void *, s32);
void apply_character_animation_distance_delta(void *, s32, f32);
void record_character_animation_status_event(s32, void *);
void reset_character_animation_action_state(void *);
s32 select_character_render_action_callback(void *);
s32 select_character_render_callback_from_animation_state(void *);
void set_character_animation_transform(void *);
extern void (*const D_0041FAD0[])();
extern u8 *D_00428160;

void func_001BFA80(u8 *arg0)
{
    f32 var_f1;
    s32 var_s0 = -1;
    s32 temp_a0;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s8 *)(arg0 + 0x1FF9)) != 0 &&
        *((f32 *)(arg0 + 0x44)) - *((f32 *)(*((u8 **)(arg0 + 0xBB4)) + 0xC)) - *((f32 *)(arg0 + 0x1848)) <=
            0.0f) {
        *(arg0 + 0x1FF9) = 0;
        *((s32 *)(arg0 + 0xB70)) = 0x10;
        reset_character_animation_action_state(arg0);
        *((s32 *)(arg0 + 0x1868)) = 8;
        set_character_animation_transform(arg0);
        *((s32 *)(arg0 + 0xCA4)) = 0;
        *((f32 *)(arg0 + 0xCA8)) = 0.06f;
    }
    temp_a0 = *((s16 *)(arg0 + 0xCB4));
    if (temp_a0 == 0 && *((s32 *)(arg0 + 0xC64)) != 0) {
        *((s32 *)(arg0 + 0xB70)) = 0x10;
        if (*((s8 *)(arg0 + 0x1FF9)) != 0) {
            *((s32 *)(arg0 + 0xB70)) += 0x100;
        }
        reset_character_animation_action_state(arg0);
        *((s16 *)(arg0 + 0xCB4)) = 1;
    } else if (temp_a0 != 0) {
        apply_character_animation_distance_delta(
            arg0, 0, -15.0f * *((f32 *)(D_00428160 + 0x8930)) * *((f32 *)(arg0 + 0xC9C)));
        if (*((f32 *)(arg0 + 0x1A40)) > 0.0f) {
            var_f1 = *((f32 *)(arg0 + 0x17D8));
        } else {
            var_f1 = *((f32 *)(arg0 + 0x17D4));
        }
        if (!(var_f1 < *((f32 *)(arg0 + 0x17D8)))) {
            var_s0 = 0xE;
        } else {
            if (*((s16 *)(arg0 + 0x13A4)) > -1) {
                var_s0 = select_character_render_action_callback(arg0);
            } else {
                var_s0 = select_character_render_callback_from_animation_state(arg0);
            }
        }
    }
    if (var_s0 >= 0 && var_s0 != *((s16 *)(arg0 + 0xCAC))) {
        *((s16 *)(arg0 + 0xCB4)) = 0;
        *((s32 *)(arg0 + 0x1774)) = 0;
        *(arg0 + 0x2004) = 1;
        *(arg0 + 0x1FFB) = 1;
        if (var_s0 != 0xF) {
            *((s16 *)(arg0 + 0xCB6)) = 0;
        }
        *(arg0 + 0x2006) = 0;
        D_0041FAD0[var_s0](arg0);
        record_character_animation_status_event(1, arg0);
        func_001AD910(arg0 + 0x1360);
    }
}
