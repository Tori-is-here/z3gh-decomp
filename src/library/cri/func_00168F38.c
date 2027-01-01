#include "common.h"

extern s32 D_003C9F50;
extern s32 D_003C9F54;

void func_00168F38(s8 arg0, s8 arg1, s8 arg2, s32 arg3)
{
    D_003C9F54 = arg3;
    (*(s8 *)((u8 *)&D_003C9F50)) = arg0;
    (*(s8 *)((u8 *)&D_003C9F50 + 1)) = arg1;
    (*(s8 *)((u8 *)&D_003C9F50 + 2)) = arg2;
}
