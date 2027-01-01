#include "common.h"

extern s32 (*D_003DCBE8)();

void func_001768F0(void)
{
    if (D_003DCBE8 != NULL) {
        D_003DCBE8();
    }
}
