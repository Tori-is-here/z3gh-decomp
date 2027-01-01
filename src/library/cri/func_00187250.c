#include "common.h"

s32 func_00101F90(s32, s32, s32);
s32 sceDmaGetChan();

void func_00187250(void)
{
    s32 temp_a0;
    s32 temp_s0;

    temp_s0 = sceDmaGetChan();
    temp_a0 = temp_s0;
    do {

    } while (func_00101F90(temp_a0, 1, 0x1E) != 0);
}
