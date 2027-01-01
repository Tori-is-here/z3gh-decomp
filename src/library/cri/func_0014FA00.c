#include "common.h"

void memset(s32 *, s32, s32);
extern s32 D_003B7358;
extern s32 D_003B7360;

void func_0014FA00(void)
{
    s32 temp_v0;

    temp_v0 = D_003B7358 - 1;
    D_003B7358 = temp_v0;
    if (temp_v0 == 0) {
        memset(&D_003B7360, 0, 0x300);
    }
}
