#include "common.h"

void func_001A3D08(u8 *arg0)
{
    s32 i;

    for (i = 0; i < 16; i++)
        arg0[i] = 0;
    for (i = 16; i < 236; i++)
        arg0[i] = (u32)((i - 16) * 0.58200f);
    for (i = 236; i < 256; i++)
        arg0[i] = 128;
}
