#include "common.h"

void func_0019D040(s32);

void func_0019CFF8(s32 arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i < arg1; i++) {
        func_0019D040(((u8 *)(arg0) + i * 0xDC8));
    }
}
