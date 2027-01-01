#include "common.h"

extern s32 (*D_003C7978)();

void func_0015F610(void)
{
    if (D_003C7978 != NULL) {
        D_003C7978();
    }
}
