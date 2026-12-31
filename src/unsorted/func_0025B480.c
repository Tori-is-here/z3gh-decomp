#include "m2c_prelude.h"
typedef struct Meters { u8 unknown_00[4]; s32 state; u8 unknown_08[4]; f32 time; u8 unknown_10[8]; f32 heights[2]; f32 charges[2]; f32 values[2]; s16 counts[2]; s16 characters[2]; } Meters;
typedef struct Gauge { u8 unknown_00[0x18]; s32 unknown_18; } Gauge;
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern s32 find_character_animation_scale_key_index(s32);
extern Gauge *func_0021EA70(s32);
extern void func_0025AAA0(s32, s32, s32, f32);
extern void func_0025ADB0(s32, s32, f32, f32, f32);
extern s32 update_render_state_token_pair(s32, u32);
void func_0025B480(Meters *meters)
{
    f32 phase;
    f32 level;
    s32 side;
    s32 i;

    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(*(u8 **)(D_00427A04 + 0x10EC), 0x4000000);
    for (i = 0; i < 2; i++) {
        side = find_character_animation_scale_key_index(meters->characters[i]) & 1;
        if (meters->state == 1 && meters->counts[i] < 3) {
            f32 charge = meters->charges[i] / 100.0f;

            if (charge > 1.0f)
                charge = 1.0f;
            charge *= 150.0f;
            if (charge > 0.0f)
                func_0025AAA0(i, side & 1, func_0021EA70(meters->characters[i])->unknown_18, charge);
        }
        if (meters->values[i] == 300.0f)
            phase = meters->time / 30.0f;
        else
            phase = meters->time / 60.0f;
        while (phase > 1.0f)
            phase -= 1.0f;
        level = meters->values[i] / 300.0f;
        if (i == 0 && meters->values[0] < meters->values[1]) {
            if (meters->state == 1)
                side |= 0x100;
            else
                side |= 0x200;
        } else if (i == 1 && !(meters->values[0] < meters->values[1])) {
            if (meters->state == 1)
                side |= 0x100;
            else
                side |= 0x200;
        }
        if (level > 1.0f)
            level = 1.0f;
        if (level < 1.0f)
            level *= 0.95f;
        if (level > 0.0f) {
            s32 token = update_render_state_token_pair(2, 0x37001);

            func_0025ADB0(i, side, level, phase, meters->heights[i]);
            update_render_state_token_pair(2, token);
        }
    }
}
