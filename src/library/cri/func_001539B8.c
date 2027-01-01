#include "common.h"

f32 cosf(f32);
f32 sqrtf(f32);

void func_001539B8(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3)
{
    f32 a = sqrtf(2.0f) - cosf(arg0 * 6.2831853f / arg1);
    f32 b = sqrtf(2.0f) - 1.0f;
    f32 c = (a - sqrtf((a + b) * (a - b))) / b;

    *arg2 = (c + c) * 4096.0f;
    *arg3 = -c * c * 4096.0f;
}
