#include "common.h"

extern s32 D_003CA648;
extern s32 D_003CA64C;
extern s32 D_003CA650;

void func_0016B538(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg0 == 0) {
        D_003CA648 = 0;
        D_003CA64C = 0;
        D_003CA650 = 0;
        return;
    }
    D_003CA648 = arg0;
    D_003CA64C = arg1;
    D_003CA650 = arg2;
}
