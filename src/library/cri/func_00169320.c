#include "common.h"

s32 func_00171E80(s32 *);
s32 func_00169258(s32);

extern s32 D_003CA0F4;
extern s8 D_003CA160;

void func_00169320(void)
{
    s32 i;

    if (func_00171E80(&D_003CA0F4) != 0) {
        for (i = 0; i < 13; i++) {
            if (*(s8 *)((u8 *)(&D_003CA160) + i * 0x30) == 1) {
                func_00169258(((u8 *)(&D_003CA160) + i * 0x30));
            }
        }
        D_003CA0F4 = 0;
    }
}
