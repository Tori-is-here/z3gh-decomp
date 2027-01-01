#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

s32 func_0019C5D0(void *);

s32 func_0019BD88(Object *arg0)
{
    s32 result;
    result = func_0019C5D0(arg0);
    if (result == 0) {
        arg0->unknown_4C = 6;
    }
    return result;
}
