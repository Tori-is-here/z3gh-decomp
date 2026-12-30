#include "m2c_prelude.h"

extern f32 D_004284B8;
s32 func_002B19B0(u8 *state, u8 *context)
{
    f32 *arguments = *(f32 **)(context + 0x2C);
    if (D_004284B8 <= arguments[0])
        return 3;
    *(s32 *)(state + 0x10) = 0;
    return 1;
}
