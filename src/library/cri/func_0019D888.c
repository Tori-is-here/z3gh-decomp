#include "common.h"

typedef struct Object {
    u8 pad_00[0xD98];
    s32 unknown_D98;
    u8 pad_D9C[0x14];
    void *unknown_DB0;
} Object;

s32 func_00182BC8(s32, s32, s32);
void func_0019D910(void *, s32, s32 *, s32 *);

void func_0019D888(Object *arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    if (arg0->unknown_DB0 != NULL) {
        func_0019D910(arg0->unknown_DB0, arg1, arg2, arg3);
        return;
    }
    if (arg0->unknown_D98 <= 0)
        *arg2 = 0;
    else
        *arg2 = func_00182BC8(arg1, 1000, arg0->unknown_D98);
    *arg3 = 1000;
}
