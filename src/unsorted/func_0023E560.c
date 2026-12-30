#include "m2c_prelude.h"

extern s32 D_00428320;
extern s32 D_00541C20[30];

void func_0023E560(void)
{
    s32 i;
    D_00428320 = 1;
    for (i = 0; i < 30; i++) {
        D_00541C20[i] = 0;
    }
}
