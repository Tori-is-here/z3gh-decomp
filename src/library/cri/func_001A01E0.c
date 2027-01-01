#include "common.h"

typedef struct Entry {
    u8 pad_00[8];
    s32 unknown_08;
    u8 pad_0C[0x38];
} Entry;

void func_001A0298(Entry *, s32);
s32 func_001A02E0(void *, s32 *);
s32 func_00191D58(void *, u32);

s32 func_001A01E0(void *arg0, Entry *arg1, s32 **arg2)
{
    s32 i;
    s32 *values = *arg2;

    for (i = 0; i < 9; i++) {
        arg1[i].unknown_08 = 0;
        func_001A0298(&arg1[i], values[i]);
    }
    if (func_001A02E0(arg0, values) != 0)
        return func_00191D58(arg0, 0xFF000302);
    return 0;
}
