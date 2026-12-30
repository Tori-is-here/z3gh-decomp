#include "m2c_prelude.h"

void advance_render_animation_node(s32 arg0, f32 arg1);
M2C_UNK collect_and_render_records_for_node();
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

extern s32 D_00428588;
typedef struct {
    s8 pad_0[0x1C];
    s32 unk_1C;
    s8 pad_20[0x14];
    s32 unk_34;
    s32 unk_38;
} S_arg0;
typedef struct {
    s8 pad_0[0x8];
    s32 unk_8;
    f32 unk_C;
} S_temp_s1;

void func_0031A1B0(S_arg0 *arg0)
{
    f32 temp_f1;
    s32 temp_a0;
    s32 temp_s0;
    S_temp_s1 *temp_s1;
    temp_s0 = arg0->unk_38;
    temp_s1 = (S_temp_s1 *)(((u8 *)arg0) + 0x30);
    temp_a0 = arg0->unk_34;
    D_004282F8 = temp_a0;
    D_00428300 = 0x3000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x3000);
    D_00427EB8 = 0;
    if (((void *)temp_s0) != 0) {
        advance_render_animation_node(temp_s0, 1.0f);
        collect_and_render_records_for_node(temp_s0);
    }
    temp_f1 = temp_s1->unk_C;
    temp_f1 += D_0042803C;
    *((f32 *)(((s8 *)(((u8 *)arg0) + 0x30)) + 0xC)) = temp_f1;
    if (temp_f1 < 179.0f) {
        return;
    } else {
        s32 *part = (s32 *)(((s8 *)temp_s1) + 8);
        if (((void *)(*part)) != 0) {
            collect_render_node_graph(*part, 1);
            temp_s1->unk_8 = 0;
        }
        D_00428588 = 1;
        arg0->unk_1C = 0;
    }
}
