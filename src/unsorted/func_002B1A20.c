#include "m2c_prelude.h"

extern f32 D_004284B8[2];
s32 func_002B1A20(u8 *state)
{
    s32 *arguments = *(s32 **)state;
    f32 end = (f32) *(s32 *)(state + 0x24);
    if (0.5f + (D_004284B8[arguments[0]] - *(f32 *)(state + 0x2C)) < end)
        return 3;
    *(s32 *)(state + 0x10) = 0;
    return 1;
}
