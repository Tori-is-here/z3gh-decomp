#include "common.h"

extern s32 (*D_003DCC04)();

void func_00176A30(void)
{
    if (D_003DCC04 != NULL) {
        D_003DCC04();
    }
}
