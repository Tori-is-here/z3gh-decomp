#include "common.h"

typedef struct Entry {
    s32 unknown_00[8];
} Entry;

typedef struct Object {
    u8 pad_00[0x20];
    s32 unknown_20;
    s32 unknown_24;
    u8 pad_28[0x10];
    Entry entries[16];
} Object;

s32 func_0016B640(const char *, ...);

extern const char D_0041B3C8[];
extern const char D_0041B418[];

s32 func_0016B248(Object *arg0, s32 arg1)
{
    if (!arg0) {
        func_0016B640(D_0041B3C8, arg1);
        return -1;
    }
    if (arg1 < 0 || arg0->unknown_24 <= arg1) {
        func_0016B640(D_0041B418);
        return -1;
    } else {
        s32 temp = (arg0->unknown_20 + arg1) % 16;
        return arg0->entries[temp].unknown_00[0];
    }
}
