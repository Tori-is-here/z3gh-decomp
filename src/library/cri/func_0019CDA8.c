#include "common.h"

typedef struct Inner {
    u8 pad_00[8];
    u32 unknown_08;
    u32 unknown_0C;
} Inner;

typedef struct Row {
    u8 pad_00[0x10];
    Inner inner;
    u8 pad_20[0x18];
    s32 unknown_38;
    u8 pad_3C[0x38];
} Row;

typedef struct Object {
    u8 pad_00[0x1280];
    Row rows[1];
} Object;

void func_0019CE20(s32 *, u32, s32 *, u32, u32);

s32 func_0019CDA8(Object *arg0, s32 arg1, u32 arg2, void **arg3)
{
    s32 *handle;
    Inner *inner;
    Row *row;
    u32 base;
    u32 size;

    *arg3 = -1;
    row = arg0->rows;
    row += arg1;
    handle = &row->unknown_38;
    inner = &row->inner;
    base = inner->unknown_08;
    size = inner->unknown_0C;
    if ((*handle) == 0)
        return 0;
    func_0019CE20(handle, ((base + size) > arg2) ? (arg2) : (arg2 - size), arg3, base, size);
    return 0;
}
