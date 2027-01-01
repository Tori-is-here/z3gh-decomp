#include "common.h"

extern s32 *D_004394E4;

s32 func_0017EF68(s32 *arg0)
{
    D_004394E4 = arg0;
    if (arg0 == 0) {
        return -1;
    }
    return ((*arg0 ^ 1) != 0) ? 0 : -1;
}
