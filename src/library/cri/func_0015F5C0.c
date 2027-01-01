#include "common.h"

extern s32 (*D_003C796C)();

void func_0015F5C0(void)
{
    if (D_003C796C != NULL) {
        D_003C796C();
    }
}
