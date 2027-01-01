#include "common.h"

typedef struct Inner {
    void *data;
    s32 size;
    s32 values[9];
    s32 unknown_2C;
} Inner;

typedef struct Entry {
    u8 pad_00[16];
    Inner inner;
    u8 pad_40[0x34];
} Entry;

void func_0018EE58(Entry *, s32, s32);

void func_0018ECE0(Entry *arg0, void **arg1, s32 *arg2, s32 arg3)
{
    Entry *entry;
    Inner *inner;
    void **data = &arg1[arg3];
    s32 *size = &arg2[arg3];

    entry = &arg0[arg3];
    inner = &entry->inner;
    func_0018EE58(entry, 2, *size != 0);
    inner->data = *data;
    inner->size = *size;
    inner->values[0] = 0;
    inner->values[1] = 0;
    inner->values[2] = 0;
    inner->values[3] = 0;
    inner->values[4] = 0;
    inner->values[5] = 0;
    inner->values[6] = 0;
    inner->values[7] = 0;
    inner->values[8] = 0;
    inner->unknown_2C = 0;
}
