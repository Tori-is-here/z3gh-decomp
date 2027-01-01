#include "common.h"

void func_00165E40(void);

extern volatile s32 D_003C7DE4;

void func_00165F50(s32 arg0)
{
    s32 var_s0;

    var_s0 = arg0;
    func_00165E40();
    var_s0 <<= 0x18;
    var_s0 = var_s0 >> 0x18;
    D_003C7DE4 = var_s0;
}
