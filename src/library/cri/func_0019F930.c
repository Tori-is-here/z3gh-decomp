#include "common.h"

typedef struct Inner {
    u8 pad_00[0x29C];
    volatile s32 unknown_29C;
    u8 pad_2A0[0x20];
    volatile s32 unknown_2C0;
} Inner;

typedef struct Object {
    u8 pad_00[0xCC0];
    Inner inner;
} Object;

extern s32 D_003DEA98;

s32 func_00182BC8(s32, s32, s32);
void func_00192010(s32 *);
void func_00192028(s32 *);

void func_0019F930(Object *arg0, s32 arg1, s32 arg2)
{
    Inner *inner = &arg0->inner;
    s32 lock[4];
    s32 time = func_00182BC8(D_003DEA98, arg1, arg2);

    func_00192010(lock);
    inner->unknown_29C += time;
    inner->unknown_2C0 += time;
    func_00192028(lock);
}
