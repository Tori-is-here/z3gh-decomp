#include "m2c_prelude.h"

extern u32 D_0049C020[];

u32 func_002B0120(s32 arg0)
{
    s32 shift = arg0 % 16 * 2;
    return (D_0049C020[arg0 / 16] & 3 << shift) >> shift;
}
