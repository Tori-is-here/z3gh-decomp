#include "m2c_prelude.h"

M2C_UNK func_00134600();
void advance_render_animation_node(s32, float);
M2C_UNK append_render_queue_record();
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428550;
extern u16 D_0058664E[];
extern s8 D_0046A5D6[];
extern void func_002FFBD0();

void func_002FFD10(u8 *arg0)
{
    u8 *temp_s3;
    s8 *var_v1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_s0_2;
    s32 var_s2;
    u8 *temp_s0;
    u8 *temp_s0_3;
    u8 *var_s0;
    u8 *var_s1;
    temp_s3 = *((u8 **)(arg0 + 0x30));
    temp_s0 = D_00428550;
    func_00134600(0, 0);
    temp_a0 = *((s32 *)(temp_s0 + 0xC));
    D_004282F8 = temp_a0;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x6000);
    var_s0 = D_00428550 + 0xC;
    D_00427EB8 = 0;
    temp_a0_2 = *((s32 *)var_s0);
    D_004282FC = 0;
    D_004282F8 = temp_a0_2;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0_2, 0x6000);
    D_00427EB8 = 0;
    temp_s0_2 = *((s32 *)temp_s3);
    if (((void *)temp_s0_2) != 0) {
        advance_render_animation_node(temp_s0_2, 1.0f);
        collect_render_queue_records(temp_s0_2);
    }
    if (*((s16 *)(temp_s3 + 0xC4)) == 2) {
        var_s2 = 0;
        var_s1 = temp_s3;
        for (; var_s2 < 0x24; var_s2 += 1) {
            var_s0 = temp_s3 + var_s2 * 4;
            if (*((u16 *)(var_s1 + 0xC6)) != 0xFFFF) {
                append_render_queue_record(*((s32 *)(var_s0 + 4)));
            }
            var_s1 += 2;
        }
    }
    flush_render_queue_records();
    var_v1 = temp_s3;
    if (*((u16 *)(((u8 *)D_0058664E) + *D_0046A5D6 * 0xB8)) & 0x5000) {
        temp_s0_3 = D_00428550;
        temp_a0_3 = *((s32 *)(temp_s0_3 + 0xC));
        D_004282F8 = temp_a0_3;
        D_00428300 = 0x6000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0_3, 0x6000);
        D_00427EB8 = 0;
        D_00427EB8 = 0;
        temp_a0_4 = *((s32 *)temp_s3);
        if (temp_a0_4 != 0) {
            collect_render_node_graph(temp_a0_4, 1);
        }
        *((s32 *)temp_s3) =
            build_render_node_from_source(*((s32 *)(*((u8 **)(*((u8 **)(temp_s0_3 + 8)) + 0x14)) + 4)), 0.0f);
        *((s16 *)(var_v1 + 0xC4)) = 3;
        *((s32 *)(temp_s3 + 0xc0)) = 0x41F00000;
        var_v1 = &func_002FFBD0;
        *((s8 **)(arg0 + 0x1C)) = (var_v1 == 0) ? (0) : (var_v1);
    }
}
