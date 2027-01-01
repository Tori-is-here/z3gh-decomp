#include "common.h"

extern s32 (*D_003DCBF8)();

void func_001769B8(void)
{
    if (D_003DCBF8 != NULL) {
        D_003DCBF8();
    }
}
