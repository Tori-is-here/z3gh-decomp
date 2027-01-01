#include "common.h"

s32 func_00167438(s32, s32, s32, s32, s32);

extern s32 D_003D08D0;
extern s32 D_003D08D8;
extern s32 D_003D0900;

void func_0016DD28(void)
{
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        if (D_003D0900 != 0) {
            func_00167438(0xF, 0, 0, 0, 0);
            D_003D0900 = 0;
        }
    }
}
