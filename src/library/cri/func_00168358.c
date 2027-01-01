#include "common.h"

s32 strlen_001284F0(const char *);
s32 func_00168300(s32, s32);

s32 func_00168358(const char *arg0, const char *arg1)
{
    s32 i;
    s32 length = strlen_001284F0(arg0);

    if (length != strlen_001284F0(arg1))
        return -1;
    for (i = 0; i < length; i++)
        if (func_00168300(arg0[i], arg1[i]) != 0)
            return -1;
    return 0;
}
