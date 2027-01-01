#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;

s32 func_0016ECE0(void)
{
    if (D_003D08D8 == 1) {
        if (D_003D08D0 <= 0)
            return 0x10;
    }
    return 0x10;
}
