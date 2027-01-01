#include "common.h"

extern s32 (*D_003DCBF0)();

void func_00176968(void)
{
    if (D_003DCBF0 != NULL) {
        D_003DCBF0();
    }
}
