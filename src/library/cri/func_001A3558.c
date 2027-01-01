#include "common.h"

typedef struct Inner {
    void *x0;
    s32 x4;
} Inner;

typedef struct Frame {
    s32 x0;
    Inner inner;
    u8 pad_0C[0x38];
    void *x44;
    s32 height;
} Frame;

typedef struct Source {
    s32 data;
    volatile s32 stride;
    s32 rows;
} Source;

typedef struct Target {
    s32 data;
    volatile s32 stride;
    s32 rows;
    s32 width;
    s32 rest[4];
} Target;

typedef struct Object {
    u8 pad_00[0x8];
    s32 x8;
    u8 pad_0C[0x30];
    s32 x3C;
} Object;

s32 sfxcnv_IsCnvUpHalf(Object *);
void func_00175CF8(Source *, Target *, s32);

void func_001A3558(Object *arg0, Frame *arg1, s32 arg2, s32 arg3)
{
    Inner *inner = &arg1->inner;
    Source source;
    Target target;
    s32 mode;
    s32 stride;

    target.data = arg2;
    stride = (s32)arg1->x44;
    target.stride = stride;
    source.data = (s32)inner->x0;
    source.stride = stride;
    source.rows = arg1->height;
    if (sfxcnv_IsCnvUpHalf(arg0) == 1)
        target.rows = arg1->height / 2;
    else
        target.rows = arg1->height;
    if (arg0->x8 != 0)
        target.width = arg0->x8;
    else
        target.width = inner->x4 * 4;
    mode = 0;
    if (arg3 == 1)
        mode = arg0->x3C;
    func_00175CF8(&source, &target, mode);
}
