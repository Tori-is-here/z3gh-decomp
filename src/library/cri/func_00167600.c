#include "common.h"

void func_001661B8(s32);
s32 func_00118650(void *, s8 *, s32);

extern s32 D_003C925C;

s32 func_00167600(void *arg0, s8 *arg1)
{
    s32 temp_s0;

    func_001661B8(0x8000);
    temp_s0 = func_00118650(arg0, arg1, D_003C925C);
    func_001661B8(0x8001);
    return temp_s0;
}
