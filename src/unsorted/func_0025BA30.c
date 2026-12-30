#include "m2c_prelude.h"

s32 func_0021E7B0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *g_render_data_base;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0025BA30(s32 arg0)
{
    s32 temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    s32 var_s0;
    void *temp_s0;
    u8 *var_s1;
    var_s1 = ((u8 *)arg0) + 0x30;
    temp_s0 = D_00427A04;
    var_s0 = func_0021E7B0(0x80000000);
    if (var_s0 == 0 || *(((s8 *)g_render_data_base) + 0x89b5) != 0) {
        return;
    }
    temp_a0 = *((s32 *)(((s8 *)temp_s0) + 0x10EC));
    D_004282F8 = temp_a0;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    collect_and_render_records_for_node(*((s32 *)(var_s1 + 4)));
    var_s0 = 0;
    do {
        temp_a0_2 = (u8 *)(*((s32 *)(var_s1 + 0xC)));
        if (temp_a0_2 != 0) {
            collect_and_render_records_for_node(temp_a0_2);
        }
        temp_a0_3 = (u8 *)(*((s32 *)(var_s1 + 0x24)));
        if (temp_a0_3 != 0) {
            collect_and_render_records_for_node(temp_a0_3);
        }
        var_s0 += 1;
        var_s1 += 4;
    } while (var_s0 < 2);
}
