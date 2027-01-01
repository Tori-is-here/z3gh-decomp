#include "common.h"

extern s32 (*D_003DCBFC)();

void func_001769E0(void)
{
    if (D_003DCBFC != NULL) {
        D_003DCBFC();
    }
}
