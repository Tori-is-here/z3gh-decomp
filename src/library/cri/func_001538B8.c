#include "common.h"

s32 memcmp(const void *, const void *, u32);

extern s32 D_00417AC0;
extern s32 D_00417AC8;

s32 func_001538B8(void *arg0)
{
    if ((memcmp(arg0, &D_00417AC0, 4U) == 0) && (memcmp(arg0 + 8, &D_00417AC8, 4U) == 0)) {
        return 1;
    }
    return 0;
}
