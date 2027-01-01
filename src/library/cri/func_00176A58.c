#include "common.h"

extern s32 (*D_003DCC08)();

void func_00176A58(void)
{
    if (D_003DCC08 != NULL) {
        D_003DCC08();
    }
}
