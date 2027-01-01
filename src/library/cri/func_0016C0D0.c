#include "common.h"

extern const char D_0041B688[];
extern const char D_0041B6A8[];
extern const char D_0041B6C8[];

typedef struct Source {
    s32 words[5];
} Source;

typedef struct Object {
    s8 unknown_00;
    s8 state;
    u8 pad_02[2];
    s32 unit;
    s32 unknown_08;
    s32 total;
    s32 position;
    volatile s32 unknown_14;
    s32 count;
    Source source;
    s32 offset;
    s32 size;
} Object;

void func_0016BC30(void *, const char *);
void func_0016BBE8(void);
void func_0016BC00(void);
u8 *func_0016BC78(Source *, s32 *);
void *memcpy(void *, const void *, u32);
void *memset(void *, s32, u32);

s32 func_0016C0D0(Object *arg0, s32 arg1, u8 *arg2)
{
    s32 offset;
    s32 available;
    s32 count;
    s32 left;
    s32 size;
    s32 rest;
    u8 *data;

    if (arg0 == 0) {
        func_0016BC30(arg0, D_0041B688);
        return 0;
    }
    if (arg1 < 0) {
        func_0016BC30(arg0, D_0041B6A8);
        return 0;
    }
    if (arg2 == 0) {
        func_0016BC30(arg0, D_0041B6C8);
        return 0;
    }
    if (arg1 == 0) {
        arg0->state = 1;
        return 0;
    }
    if (arg0->state == 2)
        return 0;
    func_0016BBE8();
    arg0->unknown_14 = 0;
    offset = arg0->position * arg0->unit;
    count = arg0->total - arg0->position;
    if (arg1 < count)
        count = arg1;
    arg0->count = count;
    if (count * arg0->unit == 0) {
        arg0->state = 1;
        func_0016BC00();
        return 0;
    }
    arg0->offset = offset;
    arg0->size = arg0->unit * count;
    arg0->state = 2;
    data = func_0016BC78(&arg0->source, &available);
    left = available - arg0->offset;
    size = arg0->size;
    if (size > left)
        size = available - arg0->offset;
    func_0016BC00();
    memcpy(arg2, data + arg0->offset, arg0->size);
    memset(arg2 + size, 0, arg0->size - size);
    func_0016BBE8();
    arg0->state = 1;
    arg0->unknown_14 = arg0->count * arg0->unit;
    arg0->position += arg0->count;
    func_0016BC00();
    return arg0->count;
}
