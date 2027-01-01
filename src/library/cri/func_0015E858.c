#include "common.h"

s32 func_00171E80(s32 *);
s32 func_0015E688(s32);

extern volatile s32 D_003C6A18;
extern volatile s8 D_003C6A28;

void func_0015E858(void)
{
    s32 i;

    if (func_00171E80(&D_003C6A18) != 0) {
        for (i = 0; i < 40; i++) {
            if (*(s8 *)((u8 *)(&D_003C6A28) + i * 0x60) == 1) {
                func_0015E688(((u8 *)(&D_003C6A28) + i * 0x60));
            }
        }
        D_003C6A18 = 0;
    }
}
