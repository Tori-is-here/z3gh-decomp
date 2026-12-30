#include "m2c_prelude.h"

extern void (*const D_00421C30[])();

void func_0022AA80(s32 arg0, s32 arg1)
{
    if (NULL != D_00421C30[arg0]) {
        D_00421C30[arg0](arg1);
    }
}
