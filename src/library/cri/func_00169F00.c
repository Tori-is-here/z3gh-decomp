#include "common.h"

u32 strlen_001284F0(const char *);

s32 func_00169F00(const char *arg0)
{
    u32 i;
    u32 size = strlen_001284F0(arg0);

    if (size > 16)
        size = 16;
    for (i = 0; i < size; i++)
        if (arg0[i] == 0x3A)
            return 1;
    return 0;
}
