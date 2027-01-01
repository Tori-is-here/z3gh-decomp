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
Row *func_00115198(Row *);
void func_00114F80(s64);

s32 func_001158A0(s32 arg0)
{
    Row *row = (Row *)(((u32)arg0 >> 10) << 6);
    s64 time;
    u32 flags;

    if (arg0 < 0 || (arg0 & 0x3FF) != row->id)
        return 0x80008002;
    if (D_003A46C8.current == arg0)
        return 0x80000010;
    if ((row->flags & 1) == 0)
        return 0;
    time = func_00115478();
    flags = row->flags;
    row->total += time - row->start;
    row->flags = flags & ~1;
    if (flags & 2) {
        func_00115198(row);
        func_00114F80(time);
    }
    return 1;
}
