#include "common.h"

void func_0010EF68(void);
s32 WaitSema(s32);

extern s32 D_003A30C4;

s32 _sceFsWaitS(void)
{
    func_0010EF68();
    WaitSema(D_003A30C4);
    return 0;
}
