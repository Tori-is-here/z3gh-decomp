#include "common.h"

typedef struct Inner {
    u8 pad_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
} Inner;

typedef struct Object {
    u8 pad_00[0x9A0];
    Inner inner;
} Object;

s32 func_0018F6C0(Object *, s32);
s32 func_0018F6A0(Object *, s32);
void func_0019D308(Object *, s32, s32);

void func_0019B298(Object *arg0)
{
    Inner *inner = &arg0->inner;

    if (inner->unknown_14 == 1 && func_0018F6C0(arg0, 1) == 0 && func_0018F6A0(arg0, 1) == 0)
        inner->unknown_14 = 0;
    if (inner->unknown_18 == 1 && func_0018F6C0(arg0, 2) == 0 && func_0018F6A0(arg0, 2) == 0)
        inner->unknown_18 = 0;
    func_0019D308(arg0, inner->unknown_14, inner->unknown_18);
}
