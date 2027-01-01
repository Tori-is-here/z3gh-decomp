#include "common.h"

static __inline__ void store_gp(void **target)
{
    __asm__ volatile("sw $28, %0" : "=m"(*target) : : "memory");
}

typedef struct Row {
    struct Row *next;
    s32 unknown_04;
    volatile s32 id;
    u32 flags;
    s64 start;
    s64 total;
    s64 limit;
    void *handler;
    void *gp;
    void *argument;
} Row;

typedef struct Pool {
    s32 pad_00[4];
    s32 used;
    Row *free;
    s32 unknown_18;
    volatile s32 current;
} Pool;

extern Pool D_003A46C8[];

Row *func_00115198(Row *);
void func_00115110(Row *);
s64 func_00115478(void);
void func_00114F80(s64);

s32 func_00115BE0(s32 arg0, s64 arg1, void *arg2, void *arg3)
{
    Row *row = (Row *)(((u32)arg0 >> 10) << 6);
    if (arg0 < 0 || (arg0 & 0x3FF) != row->id)
        return 0x80008002;
    if (D_003A46C8->current == arg0)
        return 0x80000010;
    if (row->flags & 2)
        func_00115198(row);
    row->handler = arg2;
    if (arg2 == NULL) {
        row->flags &= ~2;
    } else {
        row->limit = arg1;
        row->flags |= 2;
        store_gp(&row->gp);
        row->argument = arg3;
        if (row->flags & 1)
            func_00115110(row);
    }
    func_00114F80(func_00115478());
    return 0;
}
