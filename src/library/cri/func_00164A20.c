#include "common.h"

extern s32 D_003C7D8C;
extern s32 D_003C7D90;

void func_00164A20(s32 arg0, s32 arg1)
{
    if (arg0 == 0) {
        D_003C7D8C = 0;
        D_003C7D90 = 0;
        return;
    }
    D_003C7D8C = arg0;
    D_003C7D90 = arg1;
}
