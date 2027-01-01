#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_001940A8(s32, s32, s32);
void func_0019DDF8(s32, s32, s32);

static __inline__ s32 down(f64 value)
{
    s32 result = value;

    if (result > value)
        result--;
    return result;
}

void func_00183DC8(Object *arg0, s16 arg1, s32 arg2, s32 arg3)
{
    u32 size;
    u32 handle = arg0->unknown_40;
    func_0019DDF8(handle, 8, 0);
    func_0019DDF8(handle, 1, 1);
    func_0019DDF8(handle, 0, 0);
    func_0019DDF8(handle, 23, 4);
    size = down(arg2 * (arg3 * 1000) + 0.5);
    func_0019DDF8(handle, 45, size);
    func_0019DDF8(handle, 44, size);
    func_0019DDF8(handle, 42, size);
    func_0019DDF8(handle, 15, 2);
    func_0019DDF8(handle, 51, 0);
    func_0019DDF8(handle, 14, 0);
    func_0019DDF8(handle, 28, 0);
    func_001940A8(handle, 5, 0);
}
