#include "common.h"

typedef struct Inner {
    u8 pad_00[0x2D0];
    s32 unknown_2D0;
    s32 unknown_2D4;
} Inner;

typedef struct Object {
    u8 pad_00[0xCC0];
    Inner unknown_CC0;
} Object;

s32 func_00182BC8(s32, s32, s32);
void func_00192010(s32 *);
void func_00192028(s32 *);

void func_0019F998(Object *arg0, s32 arg1, s32 arg2)
{
    Inner *inner = &arg0->unknown_CC0;
    s32 lock[4];
    s32 time = func_00182BC8(inner->unknown_2D4, arg1, arg2);

    func_00192010(lock);
    inner->unknown_2D0 += time;
    func_00192028(lock);
}
