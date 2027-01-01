#include "common.h"

typedef struct Entry {
    s8 used;
    u8 pad_01[0x5F];
} Entry;

extern s32 D_003C6A0C;
extern volatile s32 D_003C6A08;
extern Entry D_003C6A28[];

void func_0015DCC0(Entry *, s32, s32, s32, s32);

Entry *func_0015DDC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 i;
    Entry *entry = NULL;

    for (i = 0; i < D_003C6A0C; i++) {
        entry = &D_003C6A28[D_003C6A08 + i];
        if (entry->used == 0)
            break;
    }
    if (i == D_003C6A0C)
        return NULL;
    func_0015DCC0(entry, arg0, arg1, arg2, arg3);
    return entry;
}
