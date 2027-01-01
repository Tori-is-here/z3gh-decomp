#include "common.h"

typedef struct Object {
    u8 pad_00[0x188];
    s32 unknown_188;
} Object;

extern void *D_0043954C;

s32 func_001828E0(Object *arg0)
{
    D_0043954C = arg0;
    if (arg0 == 0) {
        return -1;
    }
    return ((arg0->unknown_188 ^ 2) == 0) ? 0 : -1;
}
