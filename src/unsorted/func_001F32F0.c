#include "m2c_prelude.h"

extern s64 D_004C6F00[];

void func_001F32F0(s32 arg0)
{
    long long new_var;
    new_var = ((s64)1) << arg0;
    *D_004C6F00 &= ~new_var;
}
