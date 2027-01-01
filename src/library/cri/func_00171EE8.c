#include "common.h"

extern s32 D_00439478;

s32 func_00171EE8(s32 arg0)
{
    if (D_00439478 != 0) {
        return 0;
    }
    D_00439478 = arg0;
    return 1;
}
