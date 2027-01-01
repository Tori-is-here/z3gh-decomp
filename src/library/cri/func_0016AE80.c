#include "common.h"

extern const char D_0041B3C8[];
extern const char D_0041B3F0[];

typedef struct Row {
    s32 id;
    const u8 *name;
    s32 sum;
    void *unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
} Row;

typedef struct Object {
    s8 unknown_00;
    s8 state;
    u8 pad_02[0x1A];
    s32 index;
    s32 unknown_20;
    s32 count;
    u8 pad_28[0x10];
    Row rows[16];
} Object;

void func_0016B640(const char *, ...);
u32 strlen_001284F0(const char *);

s32 func_0016AE80(Object *arg0, const u8 *arg1, void *arg2, s32 arg3, s32 arg4)
{
    Row *row;
    s32 id;
    s32 last;
    u32 i;
    u32 size;

    if (arg0 == NULL) {
        func_0016B640(D_0041B3C8, arg1);
        return -1;
    }
    if (arg0->count >= 16)
        return -1;
    if (arg1 == NULL) {
        func_0016B640(D_0041B3F0);
        return -1;
    }
    last = (arg0->index + 15) % 16;
    id = arg0->rows[last].id == 0x7FFFFFFF ? 0 : arg0->rows[last].id + 1;
    row = &arg0->rows[arg0->index];
    row->name = arg1;
    row->id = id;
    size = strlen_001284F0((const char *)arg1);
    row->sum = 0;
    for (i = 0; i < size; i++)
        row->sum += arg1[i];
    row->unknown_10 = arg3;
    row->unknown_14 = arg4;
    row->unknown_1C = 0;
    row->unknown_18 = 0;
    row->unknown_0C = arg2;
    arg0->index = (arg0->index + 1) % 16;
    arg0->count++;
    if (arg0->state == 1)
        arg0->state = 2;
    return id;
}
