#include "common.h"

extern s32 (*D_003DCC0C)();

void func_00176A80(void)
{
    if (D_003DCC0C != NULL) {
        D_003DCC0C();
    }
}
