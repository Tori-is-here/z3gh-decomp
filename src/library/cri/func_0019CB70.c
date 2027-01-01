#include "common.h"

typedef struct Object {
    u8 pad_00[0x132C];
    s32 unknown_132C;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(Object *, s32, ...);
void func_0019CBF8(s32 *, void *, s32);

s32 func_0019CB70(Object *arg0, void *arg1, s32 arg2)
{
    if (arg1 == 0 || arg2 <= 0)
        return 0;
    if (func_00191F78(arg0) != 0)
        return func_00191D58(0, 0xFF000165);
    func_0019CBF8(&arg0->unknown_132C, arg1, arg2);
    return 0;
}
