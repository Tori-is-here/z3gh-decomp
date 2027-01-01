#include "common.h"

extern s32 (*D_003DCBCC)();

s32 func_001767E8(void)
{
    if (D_003DCBCC != 0) {
        return D_003DCBCC();
    }
    return 0;
}
