#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();

void func_002F6380(u8 *arg0)
{
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    s32 temp_a0_7;
    s32 var_s1;
    u8 *var_s0;
    temp_a0 = (u8 *)M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
    }
    var_s1 = 0;
    var_s0 = arg0;
    do {
        temp_a0_2 = (u8 *)M2C_FIELD(var_s0, s32 *, 0x28);
        if (temp_a0_2 != 0) {
            collect_render_node_graph(temp_a0_2, 1);
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 7);
    temp_a0_3 = (u8 *)M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
    }
    temp_a0_4 = (u8 *)M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_a0_4 != 0) {
        collect_render_node_graph(temp_a0_4, 1);
    }
    temp_a0_5 = (u8 *)M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_a0_5 != 0) {
        collect_render_node_graph(temp_a0_5, 1);
    }
    temp_a0_6 = (u8 *)M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_a0_6 != 0) {
        collect_render_node_graph(temp_a0_6, 1);
    }
    temp_a0_7 = M2C_FIELD(arg0, s32 *, 0x24);
    if (temp_a0_7 == 0) {
        return;
    }
    collect_render_node_graph(temp_a0_7, 1);
}
