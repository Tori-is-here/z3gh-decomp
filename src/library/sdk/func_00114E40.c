#include "common.h"

extern s32 D_003A46D0;

s32 func_00114E40(void)
{
    if (D_003A46D0 < 0)
        return 0x80008001;
    return *(volatile u32 *)0x10001010 & 3;
}
