#include "common.h"

extern s32 (*D_003DCBD8)();

void func_00176870(void)
{
    if (D_003DCBD8 != NULL) {
        D_003DCBD8();
    }
}
