#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    u8 pad_04[0xD0];
} Entry;

typedef struct Table {
    u8 pad_00[0xC];
    s32 count;
    Entry entries[1];
} Table;

extern Table *D_003DCC38;

s32 func_0017F120(Entry *);
void func_0017CE38(void);
void func_0017E980(void);

void func_0017ECF8(void)
{
    s32 i;
    s32 count = D_003DCC38->count;
    Entry *entries = D_003DCC38->entries;

    for (i = 0; i < count; i++)
        if (entries[i].unknown_00 != 1)
            func_0017F120(&entries[i]);
    func_0017CE38();
    func_0017E980();
}
