#include "common.h"

extern s32 (*D_003DCBE4)();

void func_00176918(void)
{
    if (D_003DCBE4 != NULL) {
        D_003DCBE4();
    }
}
