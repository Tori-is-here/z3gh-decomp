#include "m2c_prelude.h"

typedef struct { s8 used; u8 rest[0x29]; } Row;
typedef struct { u8 pad0[0xD]; s8 active; u8 pad1[2]; s16 count, cursor; u8 pad2[0x1F8]; Row rows[30]; } List;
extern void func_00317FD0(List *);
void func_00317F40(List *list)
{
    s16 count = 0;
    s32 i;
    for (i = 0; i < 30; i++) {
        if (list->rows[i].used != 0)
            count++;
    }
    list->count = count;
    if (list->cursor >= count)
        list->cursor = count - 1;
    if (count == 0) {
        list->cursor = 0;
        list->active = 0;
    } else {
        func_00317FD0(list);
    }
}
