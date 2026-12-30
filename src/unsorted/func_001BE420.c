#include "m2c_prelude.h"
void advance_character_frame_state_with_unit_scale(u8 *, s32);
s32 is_phase_in_window_centered_at_180(s32, f32);
void record_character_animation_status_event(s32, u8 *);
void reset_character_animation_action_state(u8 *);
s32 select_character_render_action_callback(u8 *);
s32 select_character_render_callback_from_animation_state(u8 *);
void set_character_animation_transform(u8 *);
extern void (*const D_0041FAD0[])();
extern void (*const D_0041FAF8[])();

void func_001BE420(u8 *arg0)
{
    f32 y;
    f32 x;
    f32 z;
    f32 dy;
    f32 dx;
    f32 dz;
    s32 action;
    u8 *other;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s16 *)(arg0 + 0xCB4)) == 0 && *((s32 *)(arg0 + 0xC64)) != 0) {
        *((s32 *)(arg0 + 0xB70)) = 10;
        if (*((s8 *)(arg0 + 0x1FF9)) != 0) {
            *((s32 *)(arg0 + 0xB70)) += 0x100;
        }
        *((f32 *)(arg0 + 0xCA4)) = 0.1f;
        *((f32 *)(arg0 + 0xCA8)) = 0.3f;
        reset_character_animation_action_state(arg0);
        *((s16 *)(arg0 + 0xCB4)) = 1;
    }
    if (*((s8 *)(arg0 + 0x1FF9)) != 0) {
        if (*((f32 *)(arg0 + 0x44)) - *((f32 *)(*((u8 **)(arg0 + 0xBB4)) + 0xC)) -
                *((f32 *)(arg0 + 0x1848)) <=
            0.0f) {
            *(arg0 + 0x1FF9) = 0;
            *((s32 *)(arg0 + 0xB70)) = 10;
            reset_character_animation_action_state(arg0);
            *((s32 *)(arg0 + 0x1868)) = 8;
            set_character_animation_transform(arg0);
            *((s32 *)(arg0 + 0xCA4)) = 0;
            *((f32 *)(arg0 + 0xCA8)) = 0.02f;
        }
    } else {
        other = *((u8 **)(arg0 + 0x1354));
        if (*((s8 *)(other + 0x1FF9)) != 0 &&
            !(*((f32 *)(other + 0x44)) - *((f32 *)(*((u8 **)(other + 0xBB4)) + 0xC)) -
                  *((f32 *)(other + 0x1848)) <=
              0.0f) &&
            is_phase_in_window_centered_at_180(*((s32 *)(arg0 + 0x17AC)), 180.0f) == 0) {
            z = *((f32 *)(arg0 + 0x60));
            other = *((u8 **)(arg0 + 0x1354));
            dz = z - *((f32 *)(other + 0x60));
            dz = dz * dz;
            x = *((f32 *)(arg0 + 0x68));
            y = *((f32 *)(arg0 + 0x64));
            dy = y - *((f32 *)(other + 0x64));
            dy = dy * dy;
            dx = x - *((f32 *)(other + 0x68));
            dx = dx * dx;
            if (!(dy <= 4.0f) && (dz + dx) / dy < 6.0f) {
                *(arg0 + 0x1FF9) = 1;
                *((s32 *)(arg0 + 0xB70)) = 10;
                if (*((s8 *)(arg0 + 0x1FF9)) != 0) {
                    *((s32 *)(arg0 + 0xB70)) += 0x100;
                }
                reset_character_animation_action_state(arg0);
                *((s32 *)(arg0 + 0x1868)) = 4;
                set_character_animation_transform(arg0);
                *((s32 *)(arg0 + 0xCA4)) = 0;
                *((f32 *)(arg0 + 0xCA8)) = 0.01f;
            }
        }
    }
    if (*((s16 *)(arg0 + 0x13A4)) > -1) {
        action = select_character_render_action_callback(arg0);
    } else {
        action = select_character_render_callback_from_animation_state(arg0);
    }
    if (action >= 0 && action != *((s16 *)(arg0 + 0xCAC))) {
        *((s32 *)(arg0 + 0x1770)) = 0;
        *((s16 *)(arg0 + 0xCB4)) = 0;
        if (action == 7 || action == 8) {
            *(arg0 + 0x2004) = 1;
            *(arg0 + 0x1FFB) = 1;
            if (action != 15) {
                *((s16 *)(arg0 + 0xCB6)) = 0;
            }
            *(arg0 + 0x2006) = 0;
            D_0041FAD0[action](arg0);
            record_character_animation_status_event(1, arg0);
        } else {
            *(arg0 + 0x2004) = 1;
            *(arg0 + 0x1FFB) = 1;
            *((s16 *)(arg0 + 0xCB6)) = 0;
            *(arg0 + 0x2006) = 0;
            D_0041FAF8[0](arg0);
            record_character_animation_status_event(1, arg0);
        }
    }
}
