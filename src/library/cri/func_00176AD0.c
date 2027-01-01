#include "common.h"

extern s32 (*D_003DCC14)();

void func_00176AD0(void)
{
    if (D_003DCC14 != NULL) {
        D_003DCC14();
    }
}
