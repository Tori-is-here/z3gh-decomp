#include "common.h"

typedef struct Row {
    struct Row *next;
    s32 unknown_04;
    volatile s32 id;
    s32 flags;
} Row;

typedef struct Pool {
    s32 pad_00[4];
    s32 used;
    Row *free;
    s32 unknown_18;
    s32 current;
} Pool;

extern Pool D_003A46C8;

Row *func_00115198(Row *);

s32 func_00115600(s32 arg0)
{
    Row *row = (Row *)(((u32)arg0 >> 10) << 6);

    if (arg0 < 0 || (arg0 & 0x3FF) != row->id)
        return 0x80008002;
    if (D_003A46C8.current == arg0)
        return 0x80000010;
    if (row->flags & 2)
        func_00115198(row);
    row->id = 0;
    row->flags = 0;
    row->next = D_003A46C8.free;
    D_003A46C8.free = row;
    D_003A46C8.used--;
    return 0;
}
