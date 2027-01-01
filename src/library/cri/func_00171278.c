#include "common.h"

typedef struct Object {
    s8 unknown_00;
    u8 pad_01[0xF];
    s32 unknown_10;
} Object;

s32 func_00167438(s32, s32 *, s32, s32, s32);

void func_00171278(Object *arg0)
{
    s32 handle = arg0->unknown_10;

    func_00167438(1, &handle, 1, 0, 0);
    arg0->unknown_00 = 0;
}
