#include "common.h"

extern const char D_00417210[];
extern const char D_00417218[];

s32 memcmp(const void *, const void *, u32);

s32 func_00151020(const char *arg0)
{
    if (memcmp(arg0, D_00417210, 4) == 0 || memcmp(arg0, D_00417218, 4) == 0)
        return 1;
    return 0;
}
