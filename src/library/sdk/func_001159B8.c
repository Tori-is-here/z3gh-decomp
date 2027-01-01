#include "common.h"

typedef struct Row {
    struct Row *next;
    s32 unknown_04;
    s32 id;
    u32 flags;
    s64 start;
    s64 total;
} Row;

typedef struct Pool {
    s32 pad_00[4];
    s32 used;
    Row *free;
    s32 unknown_18;
    volatile s32 current;
} Pool;

extern Pool D_003A46C8;

s64 func_00115478(void);
s32 disable_interrupts(void);
s32 enable_interrupts(void);

s64 func_001159B8(s32 arg0, s64 arg1)
{
    Row *row = (Row *)(((u32)arg0 >> 10) << 6);
    s32 enabled = disable_interrupts();
    s64 total;

    if (arg0 < 0 || (arg0 & 0x3FF) != row->id || D_003A46C8.current == arg0) {
        if (enabled != 0)
            enable_interrupts();
        return -1;
    }
    total = row->total;
    if (row->flags & 1) {
        s64 time = func_00115478();
        total += time - row->start;
        row->start = time;
        row->total = arg1;
    } else {
        row->total = arg1;
    }
    if (enabled != 0)
        enable_interrupts();
    return total;
}
