#include "common.h"

typedef struct Object {
    u8 pad_00[0x1DC];
    s32 unknown_1DC;
} Object;

void func_001880E8(Object *, s32, s32);

void func_00186CC0(Object *arg0)
{
    s32 size = arg0->unknown_1DC;

    func_001880E8(arg0, (s32)((f64)size * 0.8), size);
}
