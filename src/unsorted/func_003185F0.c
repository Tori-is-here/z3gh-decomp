#include "m2c_prelude.h"
#include "task_callback.h"

extern void func_00316F30(u8 *);
extern void func_00317C80(u8 *);
s32 build_render_node_from_source(s32 arg0, float arg1);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_00428574;
extern void func_003186C0();

void func_003185F0(void *arg0)
{
    s8 *new_var2;
    s32 temp_a0;
    s32 temp_a0_2;
    void *temp_s0;
    void *temp_s2;
    void *new_var;
    temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
    func_00317C80(temp_s0);
    func_00316F30(temp_s0);
    if (*((s16 *)temp_s0) == 5) {
        return;
    }
    *((s16 *)(((s8 *)temp_s0) + 2)) = -1;
    *((s16 *)temp_s0) = 4;
    *((s16 *)(((s8 *)temp_s0) + 4)) = 2;
    temp_s2 = D_00428574;
    temp_a0 = *((s32 *)(((s8 *)temp_s2) + 0xC));
    D_004282F8 = temp_a0;
    D_004282FC = 0;
    D_00428300 = 0x4000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x4000);
    D_00427EB8 = 0;
    temp_a0_2 = *((s32 *)((new_var2 = (new_var = temp_s0)) + 0x68));
    if (temp_a0_2 != 0) {
        collect_render_node_graph(temp_a0_2, 1);
    }
    *((s32 *)(((s8 *)new_var) + 0x68)) = build_render_node_from_source(
        *(*((s32 **)(((s8 *)(*((void **)(((s8 *)temp_s2) + 8)))) + 0x14))), 0.0f);
    set_task_callback(arg0, func_003186C0);
}
