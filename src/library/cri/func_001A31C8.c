#include "common.h"

s32 func_001A31C8(s32 arg0)
{
    if (arg0 >= 0xC0 && arg0 < 0xE0)
        return 0xC0;
    if (arg0 >= 0xE0 && arg0 < 0xF0)
        return 0xE0;
    if (arg0 == 0xBD || arg0 == 0xBF)
        return 0xBD;
    return 0;
}
