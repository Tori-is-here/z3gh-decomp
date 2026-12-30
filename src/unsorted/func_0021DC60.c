#include "m2c_prelude.h"

M2C_UNK func_0021D470();
void advance_render_animation_node(s32 a, f32 b);
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 D_00427EB8;
extern void *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0021DC60(void)
{
    s32 temp_a0;
    s32 *p;
    void *temp_s0;
    void *temp_v1;
    temp_s0 = D_00427A04;
    if (*((s32 *)(((s8 *)D_00428160) + 0x892C)) != 0) {
        return;
    }
    temp_a0 = *((s32 *)(((s8 *)temp_s0) + 0x10F0));
    D_004282FC = 0;
    D_004282F8 = temp_a0;
    D_00428300 = 0x04001000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04001000);
    D_00427EB8 = 0;
    D_00427EB8 = 0;
    temp_v1 = *((void **)(((s8 *)temp_s0) + 0x1174));
    if (temp_v1 != 0) {
        p = (s32 *)(((s8 *)temp_v1) + 0x30);
        if (((void *)p[0]) != 0) {
            advance_render_animation_node(p[0], 1.0f);
        }
        if (p[1] != 0) {
            advance_render_animation_node(p[1], 1.0f);
        }
    }
    if (*((s32 *)(((s8 *)temp_s0) + 0x1078)) != 0) {
        func_0021D470();
    }
}
