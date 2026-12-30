#include "m2c_prelude.h"

M2C_UNK func_00217CE0();
M2C_UNK func_00248510();
M2C_UNK func_002C6330();
M2C_UNK func_002C6B60();
M2C_UNK func_002D2820();
extern void *D_00427D24;

void func_002C7E30(s32 arg0) {
    if ((arg0 == 0) || (M2C_FIELD(D_00427D24, s32 *, 0x1C8) != 0)) {
        return;
    }
    func_00217CE0();
    func_00248510();
    func_002C6330(arg0);
    func_002C6B60();
    func_002D2820();
    M2C_FIELD(D_00427D24, s32 *, 0x1C8) = 1;
    M2C_FIELD(D_00427D24, s32 *, 0x1D0) = arg0;
}
