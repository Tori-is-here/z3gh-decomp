#include "common.h"

extern s32 (*D_003DCC00)();

void func_00176A08(void)
{
    if (D_003DCC00 != NULL) {
        D_003DCC00();
    }
}
