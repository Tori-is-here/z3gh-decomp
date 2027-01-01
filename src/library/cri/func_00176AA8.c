#include "common.h"

extern s32 (*D_003DCC10)();

void func_00176AA8(void)
{
    if (D_003DCC10 != NULL) {
        D_003DCC10();
    }
}
