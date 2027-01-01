#include "common.h"

typedef struct Buffer {
    s32 data;
    s32 size;
    s32 stride;
} Buffer;

typedef struct Object {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    u8 pad_20[0x20];
    s32 unknown_40;
    u8 pad_44[0x138];
    Buffer *unknown_17C;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00185FB0(void);
void func_001943C8(s32, s32, s32, s32);

extern const char D_0041CC28[];
extern const char D_0041CC60[];

void func_00183C20(Object *arg0)
{
    Buffer *buffer = arg0->unknown_17C;
    s32 data;
    s32 count;
    s32 stride;

    if (buffer == 0) {
        func_0018B740(D_0041CC28);
        return;
    }
    count = arg0->unknown_1C + 4;
    data = buffer->data;
    stride = buffer->stride;
    if (buffer->size < count * stride) {
        func_0018B740(D_0041CC60);
        return;
    }
    if (func_00185FB0() != 1)
        return;
    func_001943C8(arg0->unknown_40, data, count, stride);
}
