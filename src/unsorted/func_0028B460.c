#include "m2c_prelude.h"

s32 func_00230260();
s32 advance_pseudorandom_state();
M2C_UNK advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK set_resource_translation_context();
extern u8 D_00422E30[];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

typedef struct {
    u8 *unk_0;
    s32 unk_4;
    s8 pad_8[0x38];
    s32 unk_40;
    s8 pad_44[0x222];
    s8 unk_266;
    s8 pad_267[0x1];
    s8 unk_268;
    s8 pad_269[0x17];
    f32 unk_280;
} S_arg0;

void func_0028B460(S_arg0 *arg0)
{
    s8 *new_var4;
    f32 var_f1;
    s32 temp_a0;
    s32 temp_a0_2;
    f32 new_var3;
    s32 temp_a1;
    s32 temp_s0;
    s8 *new_var2;
    u32 temp_v1_2;
    unsigned char new_var;
    s8 temp_a2;
    s8 temp_v1;
    temp_s0 = arg0->unk_40;
    temp_a0 = arg0->unk_4;
    D_004282F8 = temp_a0;
    D_00428300 = 0x7000;
    new_var2 = (s8 *)arg0;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x7000);
    D_00427EB8 = 0;
    if (((void *)temp_s0) != 0) {
        if (func_00230260(temp_s0) == 0xFF) {
            arg0->unk_268 = arg0->unk_268 + 1;
            if (*((s8 *)(new_var2 + 0x268)) > 2) {
                arg0->unk_266 = 1;
                temp_v1_2 = advance_pseudorandom_state(0x20) + 1 & 7;
                if (temp_v1_2 >= 0) {
                    new_var3 = temp_v1_2;
                    var_f1 = new_var3;
                } else {
                    var_f1 = 2.0f * (temp_v1_2 >> (temp_a0_2 = 1) | temp_v1_2 & temp_a0_2);
                }
                arg0->unk_280 = 60.0f * var_f1;
                return;
            }
            if (*((s8 *)(new_var2 + 0x268)) == 2) {
                arg0->unk_266 = 4;
            }
            temp_a0_2 = *((s32 *)(new_var2 + 0x40));
            if (temp_a0_2 != 0) {
                collect_render_node_graph(temp_a0_2, 1);
            }
            temp_a2 = *(new_var2 + 0x267);
            new_var4 = (s8 *)arg0->unk_0;
            temp_v1 = *(new_var2 + 0x268);
            temp_a1 = temp_a2 * 3;
            new_var = *(temp_v1 + (D_00422E30 + temp_a1));
            *((s32 *)(new_var2 + 0x40)) =
                build_render_node_from_source(*((s32 *)(*((s32 *)(new_var4 + 0x14)) + new_var * 4)), 0.0f);
        }
        advance_render_animation_node(temp_s0, 1.0f);
        collect_render_queue_records(temp_s0);
    }
}
