#include "common.h"

extern s32 (*D_003DCBE0)();

void func_001768C8(void)
{
    if (D_003DCBE0 != NULL) {
        D_003DCBE0();
    }
}
