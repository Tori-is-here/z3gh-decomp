#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
} Entry;

typedef struct Object {
    u8 pad_00[0x38];
    Entry entries[16];
} Object;

s32 func_0016B640(const char *, ...);

extern const char D_0041B3C8[];
extern const char D_0041B438[];

s32 func_0016B370(Object *arg0, s32 arg1)
{
    s32 i;

    if (arg0 == NULL) {
        func_0016B640(D_0041B3C8);
        return -1;
    }
    for (i = 0; i < 16; i++)
        if (arg0->entries[i].unknown_00 == arg1)
            break;
    if (i == 16) {
        func_0016B640(D_0041B438, arg1);
        return -1;
    }
    return arg0->entries[i].unknown_18;
}
