#include "common.h"

typedef struct Entry {
    u8 pad_00[0x18];
    s32 unknown_18;
    s32 unknown_1C;
} Entry;

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 pad_02[0x1E];
    s32 unknown_20;
    s32 unknown_24;
    void *unknown_28;
    s32 unknown_2C;
    u8 pad_30[8];
    Entry entries[8];
} Object;

extern const char D_0041B4F8[];

void func_0016B640(const char *);
s32 func_0015E150(void *);
s32 func_0015E178(void *);

void func_0016B948(Object *arg0)
{
    Entry *entry;

    if (arg0->unknown_28 == NULL) {
        func_0016B640(D_0041B4F8);
        return;
    }
    entry = &arg0->entries[arg0->unknown_20];
    switch (func_0015E150(arg0->unknown_28)) {
    case 2:
        entry->unknown_1C = func_0015E178(arg0->unknown_28);
        break;
    case 3:
        entry->unknown_1C = arg0->unknown_2C;
        entry->unknown_18 = 2;
        break;
    case 4:
        arg0->unknown_01 = 3;
        break;
    }
}
