#include "common.h"

typedef struct Row {
    u8 pad_00[0x38];
    s32 unknown_38;
    u8 pad_3C[0x38];
} Row;

typedef struct Object {
    u8 pad_00[0x1280];
    Row rows[1];
} Object;

s32 func_0019CD00(s32 *, s32 *, s32 *);
s32 func_00191D58(void *, u32);

s32 func_0019CC70(Object *arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    s32 *handle;

    *arg3 = 0;
    if (*arg2 < 0)
        return 0;
    handle = &arg0->rows[arg1].unknown_38;
    if (*handle == 0)
        return 0;
    if (func_0019CD00(handle, arg2, arg3) == -1)
        return func_00191D58(arg0, 0xFF000421);
    return 0;
}
