#include "common.h"

typedef struct Inner {
    s32 unknown_00;
    s32 unknown_04;
} Inner;

typedef struct Object {
    u8 pad_00[0x4];
    Inner inner;
} Object;

s32 func_0017C8D0(Object *);
void func_00176C48(s32, u32);

void func_00176B58(Object *arg0, s32 arg1, s32 arg2)
{
    Inner *inner;

    if (func_0017C8D0(arg0) != 0) {
        func_00176C48(0, 0xFF030203);
        return;
    }
    inner = &arg0->inner;
    inner->unknown_00 = arg1;
    inner->unknown_04 = arg2;
}
