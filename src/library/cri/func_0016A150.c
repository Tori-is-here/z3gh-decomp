#include "common.h"

s32 strlen_001284F0(const char *);
s32 func_0016A0F8(s32, s32);

s32 func_0016A150(const char *arg0, const char *arg1)
{
    s32 i;
    s32 length = strlen_001284F0(arg0);

    if (length != strlen_001284F0(arg1))
        return -1;
    for (i = 0; i < length; i++)
        if (func_0016A0F8(arg0[i], arg1[i]) != 0)
            return -1;
    return 0;
}
