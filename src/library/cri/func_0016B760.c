#include "common.h"

void func_0016AE00(s8 *);
void *memset(void *, s32, u32);
void func_0016B6D8(void);
void func_0016B618(s32, s32);

extern s32 D_003CA778;
extern s8 D_003CA780;

void func_0016B760(void)
{
    s32 i;
    s32 temp_v0;

    temp_v0 = D_003CA778 - 1;
    D_003CA778 = temp_v0;
    if (temp_v0 == 0) {
        for (i = 0; i < 32; i++) {
            if (*(s8 *)((u8 *)(&D_003CA780) + i * 0x238) == 1) {
                func_0016AE00(((u8 *)(&D_003CA780) + i * 0x238));
            }
        }
        memset(&D_003CA780, 0, 0x4700);
        func_0016B6D8();
        func_0016B618(0, 0);
    }
}
