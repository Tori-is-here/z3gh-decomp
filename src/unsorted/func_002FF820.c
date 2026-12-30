#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern s32 D_0042854C;

void func_002FF820(void *arg0)
{
    u8 *temp_a0;
    u8 *temp_a0_2;
    s32 temp_a0_3;
    void *temp_s0;
    s8 *new_var2;
    if (D_0042854C != 0) {
        temp_s0 = *((void **)(((s8 *)arg0) + 0x30));
        temp_a0 = (u8 *)(*((s32 *)temp_s0));
        new_var2 = temp_s0;
        if (temp_a0 != 0) {
            collect_render_node_graph(temp_a0, 1);
            *((s32 *)new_var2) = 0;
        }
        temp_a0_2 = (u8 *)(*((s32 *)(((s8 *)temp_s0) + 4)));
        if (temp_a0_2 != 0) {
            collect_render_node_graph(temp_a0_2, 1);
            *((s32 *)(new_var2 + 4)) = 0;
        }
        temp_a0_3 = *((s32 *)(new_var2 + 8));
        if (temp_a0_3 != 0) {
            collect_render_node_graph(temp_a0_3, 1);
            *((s32 *)(((s8 *)temp_s0) + 8)) = 0;
        }
        release_pool_block(temp_s0);
        retire_tcb_record(arg0);
    }
}
