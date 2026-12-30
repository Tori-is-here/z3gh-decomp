#include "m2c_prelude.h"

M2C_UNK func_0023E300();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_00421FBA[];

void func_0023C0A0(u8 *arg0)
{
    s16 temp_a0_3;
    s32 temp_a0;
    s32 temp_a0_2;
    int temp_a1;
    s32 temp_a2;
    u8 *temp_s0;
    s8 *new_var;
    temp_s0 = arg0 + 0x30;
    temp_a0 = *((s32 *)(arg0 + 0x44));
    if (((void *)temp_a0) != 0) {
        retire_tcb_record(temp_a0);
        *((s32 *)(temp_s0 + 0x14)) = 0;
    }
    new_var = (s8 *)temp_s0;
    temp_a0_2 = *((s32 *)(new_var + 0x10));
    if (((void *)temp_a0_2) != 0) {
        collect_render_node_graph(temp_a0_2, 1);
        *((s32 *)(new_var + 0x10)) = 0;
    }
    temp_a2 = *((s32 *)(new_var + 0xC));
    temp_a1 = temp_a2 * 0xC;
    temp_a0_3 = *((s16 *)(((u8 *)D_00421FBA) + temp_a1));
    if (temp_a0_3 != -1) {
        func_0023E300(temp_a0_3, temp_a1, temp_a2);
    }
}
