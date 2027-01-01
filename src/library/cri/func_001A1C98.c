#include "common.h"

void func_001A1DD8(s32 *);
extern s32 D_0044AA58;
extern s32 D_0044AA64;

void func_001A1C98(void)
{
    s32 temp_v0;

    temp_v0 = D_0044AA64 - 1;
    D_0044AA64 = temp_v0;
    if (temp_v0 <= 0) {
        func_001A1DD8(&D_0044AA58);
    }
}
