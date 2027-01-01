#include "common.h"

s32 func_001A1FE8(void *, s32, s32 *);
s32 func_001A2D48(void *, s32, s32 *);

s32 func_00185B08(void *arg0)
{
    s32 found;
    s32 kind;

    if (func_001A1FE8(arg0, 0xE0, &found) == 0 || found == 0)
        return 0;
    if (func_001A2D48(arg0, 0xE0, &kind) == 0)
        return 0;
    return kind == 3;
}
