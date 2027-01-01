#include "common.h"

s32 func_001828E0(void *);
s32 func_00180030(void *, u32);
s32 func_00181D90(void *);
s32 func_00181FB8(void *, s32, s32);

s32 func_00180228(void *arg0, void *arg1)
{
    s32 kind;
    u32 error;

    if (func_001828E0(arg0) != 0)
        return func_00180030(NULL, 0xFF03020A);
    error = 0xFF030305;
    do {
        kind = func_00181D90(arg1);
        if (kind == 0)
            break;
        if (kind & 0xCC) {
            error = 0;
            break;
        }
    } while (func_00181FB8(arg1, 1, 4) == 4);
    return func_00180030(arg0, error);
}
