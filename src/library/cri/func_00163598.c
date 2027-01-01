#include "common.h"

s32 strlen_001284F0(const char *);

void func_00163598(char *arg0)
{
    s32 length = strlen_001284F0(arg0);
    s32 i;

    for (i = 0; (u32)i < length + 1; i++)
        if (arg0[i] > 96 && arg0[i] <= 122)
            arg0[i] -= 0x20;
}
