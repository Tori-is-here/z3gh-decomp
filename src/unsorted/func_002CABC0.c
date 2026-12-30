#include "m2c_prelude.h"

M2C_UNK func_00134600();
M2C_UNK func_002C89D0();
M2C_UNK func_0031C640();
void advance_render_animation_node(unsigned int arg0, float arg1);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_002CA950();

extern void func_002C87D0();
void func_002CABC0(void *arg0)
{
    void (*var_v1)();
    s32 temp_a0;
    s32 temp_a0_2;
    unsigned int temp_s2;
    void *temp_s0;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    func_002C87D0(temp_s0, 0);
    temp_a0 = *((s32 *)(((s8 *)temp_s0) + (4 & 0xFFFFFFFFFFFFFFFFu)));
    D_004282F8 = temp_a0;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x2000);
    D_00427EB8 = 0;
    D_00427EB8 = 0;
    temp_a0_2 = *((s32 *)(((s8 *)temp_s0) + 4));
    D_004282F8 = temp_a0_2;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0_2, 0x2000);
    D_00427EB8 = 0;
    temp_s2 = *((s32 *)(((s8 *)temp_s0) + 8));
    if (temp_s2 != 0) {
        advance_render_animation_node(temp_s2, 1.0f);
        collect_render_queue_records(temp_s2);
    }
    func_002C89D0(temp_s0);
    flush_render_queue_records();
    func_00134600(0, 0);
    func_0031C640();
    temp_s2 = *((u8 *)(((s8 *)temp_s0) + 0xC1)) + 1;
    *(((s8 *)temp_s0) + 0xC1) = temp_s2;
    *((s32 *)(((s8 *)temp_s0) + (temp_a0 = 0xD8))) = 0x41F00000;
    *(((s8 *)temp_s0) + 0xC4) = 9;
    if (&func_002CA950 == 0) {
        var_v1 = 0;
    } else {
        var_v1 = &func_002CA950;
    }
    *((void (**)())(((s8 *)arg0) + 0x1C)) = var_v1;
}
