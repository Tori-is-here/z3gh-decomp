#include "common.h"

extern u8 D_003DCCB0[];
extern u8 D_003DCE30[];
extern u8 *D_003DCCA4;

void func_001822A0(void)
{
    s32 i;
    u8 *data = D_003DCCB0;

    for (i = 0; i < 384; i++)
        *data++ = 0;
    for (i = 0; i < 256; i++)
        *data++ = i;
    for (i = 0; i < 384; i++)
        *data++ = 0xFF;
    D_003DCCA4 = D_003DCE30;
}
