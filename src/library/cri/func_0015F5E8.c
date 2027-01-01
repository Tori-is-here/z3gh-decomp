#include "common.h"

extern s32 (*D_003C7970)();

void func_0015F5E8(void)
{
    if (D_003C7970 != NULL) {
        D_003C7970();
    }
}
