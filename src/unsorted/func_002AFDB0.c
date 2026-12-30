#include "m2c_prelude.h"

extern s8 D_004C6F10[];
extern s16 D_00496098[];
extern u8 D_0049C020[][17 * 17 * 16];
void func_002AFDB0(void)
{
    s8 side = D_004C6F10[0];
    u8 *data = D_0049C020[side] + 0x80;
    s32 value = D_00496098[0];
    if (value < *(s8 *)(data + 0x1204))
        *(s8 *)(data + 0x1204) = value;
}
