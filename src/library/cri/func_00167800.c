#include "common.h"

s32 strlen_001284F0(const char *);

void func_00167800(char *arg0)
{
    u32 i;
    u32 size = strlen_001284F0(arg0);

    for (i = 0; i < size; i++) {
        if (arg0[i] == 0x2F)
            arg0[i] = 0x5C;
        if ((u8)arg0[i] >= 0x61 && (u8)arg0[i] <= 0x7A)
            arg0[i] -= 0x20;
    }
}
