#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void func_003045C0(void *arg0)
{
    void *new_var4;
    s32 var_s1;
    s8 *new_var2;
    u8 *var_s0;
    u8 *data = ((u8 *)arg0) + 0x2c;
    new_var4 = *((void **)(data + 0x4));
    var_s1 = 0;
    var_s0 = new_var4;
    for (; var_s1 < 0x27; var_s1 += 1) {
        u8 *part = var_s0 + 0x2c;
        if (((u8 *)(*((s32 *)(var_s0 + 0x30)))) != 0) {
            collect_render_node_graph(*((s32 *)(var_s0 + 0x30)), 1);
            *((s32 *)(part + 4)) = 0;
        }
        new_var2 = (s8 *)part;
        if (((u8 *)(*((s32 *)(new_var2 + 8)))) != 0) {
            collect_render_node_graph(*((s32 *)(new_var2 + 8)), 1);
            *((s32 *)(new_var2 + 8)) = 0;
        }
        var_s0 += 0x1c;
    }

    release_pool_block(new_var4);
    retire_tcb_record(arg0);
}
