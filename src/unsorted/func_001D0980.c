#include "m2c_prelude.h"

extern u8 *D_00428160;
s32 func_001D0980(u8 *state)
{
    f32 end = (f32) *(s32 *)(state + 0x24);
    if (0.5f + (*(f32 *)(D_00428160 + 0x8954) - *(f32 *)(state + 0x2C)) < end)
        return 3;
    *(s32 *)(state + 0x10) = 0;
    return 1;
}
