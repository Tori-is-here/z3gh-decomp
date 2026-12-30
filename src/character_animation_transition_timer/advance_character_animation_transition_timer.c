#include "m2c_prelude.h"
void set_character_animation_state_mode(u8 *, s32);
s32 count_character_animation_selector_matches(s32, s32);
extern s32 g_character_animation_action_map_004209D0[];
extern u8 *D_00428160;
extern u8 D_00496120[];
void advance_character_animation_transition_timer(u8 *arg0)
{
    f32 var_f21;
    f32 temp_f20;
    f32 var_f3;
    f32 temp_f1;
    u8 *context = D_00428160;
    u8 *anim;
    s32 i;
    u8 *p;
    u8 *entry;
    s32 frame;
    s32 *table;
    s32 selector;
    s32 result;
    if (*((f32 *)(arg0 + 0x1A40)) <= 0.0f) {
        return;
    }
    p = *((u8 **)(arg0 + 0x1CF4));
    anim = *((u8 **)(arg0 + 0xBB0));
    selector = *((s32 *)(arg0 + 0x1CFC));
    frame = *((s16 *)(p + 0x16));
    table = g_character_animation_action_map_004209D0;
    if (frame < 0) {
        frame = *((s32 *)(arg0 + 0xBA4));
    }
    for (; table[0] != -1; table += 3) {
        if (selector == table[0] && frame >= table[1]) {
            result = table[2];
            goto found;
        }
    }

    result = 0;
found:
    if (result == 1) {
        return;
    }

    {
        s32 rate = *((s16 *)(anim + 0xC));
        f32 scale = *((f32 *)(context + 0x8930));
        f32 speed = *((f32 *)(arg0 + 0x1A44));
        var_f21 = rate / 100.0f;
        temp_f20 = scale * speed;
    }
    if (*((s16 *)anim) != 0 && count_character_animation_selector_matches(0, 0x1B) > 0) {
        var_f21 *= 2.0f;
    }
    if (*((s8 *)(arg0 + 0x2010)) != 0) {
        p = *((u8 **)(arg0 + 0x1CF4));
        var_f3 = 100.0f;
        frame = *((s16 *)(p + 0x34));
        for (i = 0; i < frame; i++, p += 2) {
            entry = D_00496120 + *((s16 *)(p + 0x36)) * 0x28;
            if (*(entry + 0x15) == 0x17) {
                var_f3 -= *((s16 *)(entry + 0x16)) * (100.0f + *((f32 *)(arg0 + 0x1FB8))) / 100.0f;
            }
        }

        var_f3 = 2.0f * var_f3 / 100.0f;
        var_f21 *= (var_f3 <= 0.0f) ? (0.0f) : (var_f3);
    }
    temp_f1 = *((f32 *)(arg0 + 0x1A40)) - temp_f20 * var_f21;
    *((f32 *)(arg0 + 0x1A40)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        *((f32 *)(arg0 + 0x17D4)) = 0.0f;
        *(arg0 + 0x200F) = 1;
        if (*((s8 *)(arg0 + 0x2010)) != 0) {
            set_character_animation_state_mode(arg0, 1);
        }
    }
}
