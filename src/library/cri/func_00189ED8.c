#include "common.h"

void func_001A4638(u8 *, s32, s32, s32);
s32 func_00188E28(void *);

void func_00189ED8(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;

    var_s0 = arg1 & 0xFF;
    var_s1 = arg2 & 0xFF;
    var_s2 = arg3 & 0xFF;
    func_001A4638(func_00188E28(arg0), var_s0, var_s1, var_s2);
}
