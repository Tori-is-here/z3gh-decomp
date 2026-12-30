#include "m2c_prelude.h"

M2C_UNK func_00229820();
s32 func_00229CD0();
M2C_UNK func_0023E4C0();
M2C_UNK func_00244210();
M2C_UNK func_0025EA50();
M2C_UNK func_002D5BB0();
M2C_UNK func_002F3A90();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_records_by_masks();
extern u8 *D_00427A04;
extern void *D_0042827C;

void func_0021F000(void)
{
    u8 *temp_s0;
    temp_s0 = D_00427A04;
    M2C_FIELD(temp_s0, s32 *, 0x10B0) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x1078) = 0;
    if (func_00229CD0() == -1) {
        func_00229820();
        M2C_FIELD(temp_s0, s16 *, 0x10C4) = 0;
    }
    func_0023E4C0();
    M2C_FIELD(temp_s0, s32 *, 0x116C) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x1170) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x1174) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x1178) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x117C) = 0;
    if (D_0042827C != 0) {
        collect_render_node_graph(D_0042827C, 1);
        D_0042827C = 0;
    }
    func_00244210();
    func_0025EA50();
    func_002D5BB0();
    func_002F3A90();
    retire_tcb_records_by_masks(0x1000, 0x02000000, 0);
}
