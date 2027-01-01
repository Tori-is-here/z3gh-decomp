#include "common.h"

extern s32 (*D_003DCBDC)();

s32 func_00176898(void)
{
    if (D_003DCBDC != 0) {
        return D_003DCBDC();
    }
    return 0;
}
