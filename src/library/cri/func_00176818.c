#include "common.h"

extern s32 (*D_003DCBD0)();

s32 func_00176818(void)
{
    if (D_003DCBD0 != 0) {
        return D_003DCBD0();
    }
    return 0;
}
