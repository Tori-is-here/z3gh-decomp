#include "common.h"

extern s32 D_003CA658;
extern s32 D_003CA65C;

void func_0016B618(s32 arg0, s32 arg1)
{
    if (arg0 == 0) {
        D_003CA658 = 0;
        D_003CA65C = 0;
        return;
    }
    D_003CA658 = arg0;
    D_003CA65C = arg1;
}
