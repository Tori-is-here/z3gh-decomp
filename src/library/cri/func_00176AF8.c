#include "common.h"

extern s32 (*D_003DCC18)();

void func_00176AF8(void)
{
    if (D_003DCC18 != NULL) {
        D_003DCC18();
    }
}
