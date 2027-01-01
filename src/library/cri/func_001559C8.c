#include "common.h"

typedef struct Entry {
    s8 unknown_00;
    s8 unknown_01;
    u16 unknown_02;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Entry;

extern s32 D_003B9278;
extern u16 D_003B9258[];
extern Entry D_003B9158[];

void func_001559C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Entry *entry;
    D_003B9278 %= 16;

    entry = &D_003B9158[D_003B9278];
    if (arg1 == 0)
        D_003B9258[arg0]++;
    entry->unknown_00 = arg0;
    entry->unknown_01 = arg1;
    entry->unknown_02 = D_003B9258[arg0];
    entry->unknown_04 = arg2;
    entry->unknown_08 = arg3;
    entry->unknown_0C = arg4;
    D_003B9278++;
}
