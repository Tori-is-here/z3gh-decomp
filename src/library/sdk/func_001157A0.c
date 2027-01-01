#include "common.h"

typedef struct Row {
    struct Row *next;
    s32 unknown_04;
    s32 id;
    s32 flags;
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
void func_00115110(Row *);
void func_00114F80(s64);

s32 func_001157A0(s32 arg0)
{
    Row *row = (Row *)(((u32)arg0 >> 10) << 6);
    s64 time;

    if (arg0 < 0 || (arg0 & 0x3FF) != row->id)
        return 0x80008002;
    if (D_003A46C8.current == arg0)
        return 0x80000010;
    if (row->flags & 1)
        return 1;
    time = func_00115478();
    row->start = time;
    row->flags |= 1;
    if (row->flags & 2) {
        func_00115110(row);
        func_00114F80(time);
    }
    return 0;
}
