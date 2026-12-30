#include "m2c_prelude.h"

f32 floorf_0011F280(f32);
void set_render_record_value(void *, s32, f32);
void set_resource_translation_context(s32, s32);
void update_render_animation_node(void *);
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *D_0042827C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0021D690(void)
{
    void *temp_s0;
    f32 state;
    f32 *value_ptr;
    f32 value;
    f32 scaled;
    f32 rounded;
    s32 resource;
    temp_s0 = D_00427A04;
    state = *((f32 *)(((u8 *)temp_s0) + 0x1074));
    value_ptr = (f32 *)(((u8 *)temp_s0) + 0x780);
    if (state == -2.0f || state == -1.0f) {
        return;
    }
    value = *value_ptr;
    if (value < 0.0f) {
        value = 0.0f;
    }
    scaled = value / 60.0f;
    rounded = floorf_0011F280(scaled);
    if (rounded < scaled) {
        rounded += 1.0f;
    }
    if (*((f32 *)(((u8 *)D_0042827C) + 0x10)) == ((s32)rounded)) {
        return;
    }
    resource = *((s32 *)(((u8 *)temp_s0) + 0x10EC));
    D_004282F8 = resource;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x04000000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_render_record_value(D_0042827C, 1, (s32)rounded);
    update_render_animation_node(D_0042827C);
}
