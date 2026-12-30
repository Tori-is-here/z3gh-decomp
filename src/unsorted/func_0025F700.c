#include "m2c_prelude.h"

void func_0021EB70(s32 arg0, f32 arg1, f32 arg2, f32 arg3);

s32 func_0025F700(void *arg0, void *arg1)
{
    s32 *p = *(s32 **)((s8 *)arg1 + 0x2C);
    func_0021EB70(p[3], (f32)p[2], (f32)p[1], (f32)p[0]);
    return 1;
}
