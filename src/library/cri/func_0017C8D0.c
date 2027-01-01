#include "common.h"

extern s32 *D_004394D8;

s32 func_0017C8D0(s32 *arg0)
{
    D_004394D8 = arg0;
    if (arg0 == 0) {
        return -1;
    }
    return ((*arg0 ^ 2) == 0) ? 0 : -1;
}
