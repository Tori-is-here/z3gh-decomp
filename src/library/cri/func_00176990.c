#include "common.h"

extern s32 (*D_003DCBF4)();

void func_00176990(void)
{
    if (D_003DCBF4 != NULL) {
        D_003DCBF4();
    }
}
