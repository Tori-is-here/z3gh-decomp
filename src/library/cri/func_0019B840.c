#include "common.h"

typedef struct Inner {
    u8 pad_000[0x278];
    s32 unknown_278;
    s32 unknown_27C;
} Inner;

typedef struct Object {
    u8 pad_000[0xCC0];
    Inner inner;
} Object;

s32 func_0019B920(Object *);
s32 func_0019E0E8(Object *, s32);
s32 func_0019B9C0(Object *);
s32 func_0019BA78(Object *);
s32 func_0019EE20(Object *, s32 *, s32 *);
s32 func_00182BC8(s32, s32, s32);
s32 func_0019F218(s32, s32, s32, s32);

s32 func_0019B840(Object *arg0)
{
    s32 first;
    s32 second;
    s32 start;
    s32 rate;
    Inner *inner;

    if (func_0019B920(arg0) != 0)
        return 1;
    if (func_0019E0E8(arg0, 5) == 1 && func_0019B9C0(arg0) != 0)
        return 1;
    if (func_0019E0E8(arg0, 6) == 1 && func_0019BA78(arg0) != 0)
        return 1;
    func_0019EE20(arg0, &first, &second);
    inner = &arg0->inner;
    rate = inner->unknown_27C;
    start = inner->unknown_278;
    return func_0019F218(first, second, start - func_00182BC8(func_0019E0E8(arg0, 69), rate, 1000000),
                         rate) != 0;
}
