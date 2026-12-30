#include "m2c_prelude.h"

void *acquire_render_record_node(void *a0, float a1);
void *build_render_node_from_source(void *a0, float a1);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *g_mode_reset_word_004284D8;

void func_002BF5E0(void *arg0)
{
    void **new_var2;
    s32 temp_a0;
    s32 temp_a0_10;
    s32 *new_var5;
    s8 *new_var3;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s8 *new_var;
    s8 *new_var4;
    s32 temp_a0_6;
    s32 temp_a0_7;
    void *temp_s0;
    temp_s0 = g_mode_reset_word_004284D8;
    temp_a0 = *((s32 *)(((s8 *)temp_s0) + 0x10));
    D_004282F8 = temp_a0;
    new_var3 = temp_s0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00427EB8 = 0;
    new_var = arg0;
    temp_a0_2 = *((s32 *)new_var);
    new_var4 = temp_s0;
    if (temp_a0_2 != 0) {
        collect_render_node_graph(temp_a0_2, 1);
    }
    *((s32 *)new_var) = (s32)acquire_render_record_node(
        *((void **)(*((s32 *)(((u8 *)(*((void **)(new_var4 + 12)))) + 0x1C)) + 8)), 0.0f);
    temp_a0_3 = *((s32 *)(new_var + 4));
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
    }
    *((s32 *)(new_var + 4)) = (s32)acquire_render_record_node(
        *((void **)(*((s32 *)(((u8 *)(*((void **)(new_var4 + 12)))) + 0x1C)) + 0x14)), 0.0f);
    temp_a0_4 = *((s32 *)(new_var + 8));
    if (temp_a0_4 != 0) {
        collect_render_node_graph(temp_a0_4, 1);
    }
    *((s32 *)(new_var + 8)) = (s32)acquire_render_record_node(
        *((void **)(*((s32 *)(((u8 *)(*((void **)(new_var4 + 12)))) + 0x1C)) + 0x20)), 0.0f);
    temp_a0_5 = *((s32 *)(new_var + 0xC));
    if (temp_a0_5 != 0) {
        collect_render_node_graph(temp_a0_5, 1);
    }
    *((s32 *)(new_var + 0xC)) = (s32)acquire_render_record_node(
        *((void **)(*((s32 *)(((u8 *)(*((void **)(new_var3 + 12)))) + 0x1C)) + 0xAC)), 0.0f);
    temp_a0_6 = *((s32 *)(new_var + 0x40));
    if (temp_a0_6 != 0) {
        collect_render_node_graph(temp_a0_6, 1);
    }
    *((s32 *)(new_var + 0x40)) = (s32)acquire_render_record_node(
        *((void **)(*((s32 *)(((u8 *)(*((void **)(new_var3 + 12)))) + 0x1C)) + 0x2C)), 0.0f);
    temp_a0_7 = *((s32 *)(new_var + 0x44));
    if (temp_a0_7 != 0) {
        collect_render_node_graph(temp_a0_7, 1);
    }
    *((s32 *)(new_var + 0x44)) = (s32)acquire_render_record_node(
        *((void **)(((s8 *)(*(new_var2 = (void **)(((s8 *)(*((void **)(new_var3 + 12)))) + 0x1C)))) + 0x38)),
        0.0f);
    temp_a0_2 = *((s32 *)(new_var + 0x48));
    if (temp_a0_2 != 0) {
        collect_render_node_graph(temp_a0_2, 1);
    }
    new_var5 = *((void **)(new_var3 + 12));
    *((s32 *)(new_var + 0x48)) =
        (s32)build_render_node_from_source(*((void **)(*(new_var5 + 5) + 0x10)), 0.0f);
    new_var3--;
    if (((void *)(*((s32 *)(new_var + 0x4C)))) != 0) {
        collect_render_node_graph(*((s32 *)(new_var + 0x4C)), 1);
        *((s32 *)(new_var + 0x4C)) = 0;
    }
    temp_a0_10 = *((s32 *)(new_var + 0x50));
    new_var3++;
    if (temp_a0_10 != 0) {
        collect_render_node_graph(temp_a0_10, 1);
    }
    *((s32 *)(new_var + 0x50)) = (s32)acquire_render_record_node(
        *((void **)(*((s32 *)(((u8 *)(*(((s32 *)new_var3) + 3))) + 0x1C)) + 0x9C)), 0.0f);
}
