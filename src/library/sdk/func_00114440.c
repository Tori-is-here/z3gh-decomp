#include "common.h"

u32 *func_00114440(u32 *arg0, u32 *arg1, u32 arg2)
{
    while (*arg0 != arg2 && arg0 < arg1)
        arg0++;
    return arg0 < arg1 ? arg0 : NULL;
}
