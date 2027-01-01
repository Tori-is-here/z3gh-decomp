#include "common.h"

s32 memcmp(const void *, const void *, u32);

extern s32 D_00417200;
extern s32 D_00417208;

s32 func_00150738(void *arg0)
{
    if ((memcmp(arg0, &D_00417200, 4U) == 0) && (memcmp(arg0 + 8, &D_00417208, 4U) == 0)) {
        return 1;
    }
    return 0;
}
