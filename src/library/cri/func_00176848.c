#include "common.h"

extern s32 (*D_003DCBD4)();

void func_00176848(void)
{
    if (D_003DCBD4 != NULL) {
        D_003DCBD4();
    }
}
