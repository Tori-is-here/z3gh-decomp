#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[0x1C8];
    s32 unknown_1DC;
} Object;

void func_001880E8(Object *, s32, s32);

void func_00188AF0(Object *arg0, f32 arg1)
{
    s32 limit = arg0->unknown_1DC;
    s32 size = arg0->unknown_10 / 0x4000 * 2048 * arg1;

    func_001880E8(arg0, size > limit ? limit : size, limit);
}
