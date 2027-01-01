#include "common.h"

void func_00191D58(s32, s32);
extern s32 D_0041ED84;

void func_0019ADC8(void)
{
    if (D_0041ED84 != 0x5A5A5A5A) {
        func_00191D58(0, 0xFF000201);
    }
}
