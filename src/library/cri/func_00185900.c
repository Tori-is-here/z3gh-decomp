#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Entry;

typedef struct Object {
    u8 pad_00[0xB8];
    s32 unknown_B8;
    s32 unknown_BC;
    s32 unknown_C0;
    Entry entries[8];
} Object;

void func_00189500(Object *, s32);

void func_00185900(Object *arg0)
{
    s32 i;

    arg0->unknown_B8 = 0;
    arg0->unknown_BC = 0;
    arg0->unknown_C0 = 0;
    for (i = 0; i < 8; i++) {
        arg0->entries[i].unknown_00 = 0;
        arg0->entries[i].unknown_04 = 0;
        arg0->entries[i].unknown_08 = 0;
        arg0->entries[i].unknown_0C = 0;
        arg0->entries[i].unknown_10 = 0x11;
    }
    func_00189500(arg0, 0);
}
