#include "common.h"

extern s32 *D_00430C68;
extern s32 *D_00430C6C;
extern s32 *D_00430C70;
extern s32 D_003A6350;

s32 iSignalSema(s32);

void func_0011A720(u32 arg0)
{
    s32 *data = (s32 *)(arg0 | 0x20000000);

    if (D_00430C68 != NULL)
        *D_00430C68 = data[0];
    if (D_00430C6C != NULL)
        *D_00430C6C = data[1];
    if (D_00430C70 != NULL)
        *D_00430C70 = data[36];
    iSignalSema(D_003A6350);
}
