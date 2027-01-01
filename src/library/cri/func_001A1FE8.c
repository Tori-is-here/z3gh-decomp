#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    void *unknown_04;
} Object;

s32 func_001A1E88(Object *);
void *func_001A2128(void *, s32);

s32 func_001A1FE8(Object *arg0, u8 arg1, s32 *arg2)
{
    void *data = arg0->unknown_04;

    *arg2 = 0;
    if (func_001A1E88(arg0) == 0)
        return 0;
    if (func_001A2128(data, arg1) != NULL)
        *arg2 = 1;
    else
        *arg2 = 0;
    return 1;
}
