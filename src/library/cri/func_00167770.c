#include "common.h"

s32 func_00171E80(s32 *);
s32 func_001676A8(s32);

extern s32 D_003C9260;
extern s8 D_003C92D0;

void func_00167770(void)
{
    s32 i;

    if (func_00171E80(&D_003C9260) != 0) {
        for (i = 0; i < 40; i++) {
            if (*(s8 *)((u8 *)(&D_003C92D0) + i * 0x48) == 1) {
                func_001676A8(((u8 *)(&D_003C92D0) + i * 0x48));
            }
        }
        D_003C9260 = 0;
    }
}
