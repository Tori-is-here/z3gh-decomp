#include "common.h"

static __inline__ void *get_gp(void)
{
    void *gp;

    __asm__ volatile("move %0, $28" : "=r"(gp));
    return gp;
}

typedef struct Entry {
    void *function;
    s32 argument;
    void *gp;
} Entry;

typedef struct Table {
    u8 pad_00[0xC];
    Entry entries[1];
} Table;

typedef struct Object {
    u8 pad_00[0x40];
    Table *unknown_40;
} Object;

void *func_00107D60(Object *arg0, s32 arg1, void *arg2, s32 arg3)
{
    Table *table = arg0->unknown_40;
    void *old = table->entries[arg1].function;
    table->entries[arg1].function = arg2;
    table->entries[arg1].argument = arg3;
    table->entries[arg1].gp = get_gp();
    return old;
}
