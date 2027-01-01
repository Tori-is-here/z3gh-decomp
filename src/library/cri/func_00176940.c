#include "common.h"

extern s32 (*D_003DCBEC)();

void func_00176940(void)
{
    if (D_003DCBEC != NULL) {
        D_003DCBEC();
    }
}
