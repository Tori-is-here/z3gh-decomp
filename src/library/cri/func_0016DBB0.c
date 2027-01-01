#include "common.h"

s32 func_00167438(s32, s32 *, s32, s32, s32);

extern s32 D_003D08D0;
extern s32 D_003D08D8;

void func_0016DBB0(s32 arg0)
{
    s32 args[4];

    if (D_003D08D8 == 1 && D_003D08D0 <= 0)
        return;
    args[0] = arg0;
    func_00167438(11, args, 1, 0, 0);
}
