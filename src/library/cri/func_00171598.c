#include "common.h"

char *strncpy_00128990(char *, const char *, u32);

extern s8 D_003D9B40;
extern s32 D_00439470;

void func_00171598(s8 *arg0)
{
    strncpy_00128990(&D_003D9B40, arg0, 0x7F);
    if ((*(s32(**)(s32, s8 *))((u8 *)&D_00439470)) != 0) {
        (*(s32(**)(s32, s8 *))((u8 *)&D_00439470))((*(s32 *)((u8 *)&D_00439470 + 4)), &D_003D9B40);
    }
}
