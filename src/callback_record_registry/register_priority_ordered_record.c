#include "m2c_prelude.h"

void *memset_00125858(void *, s32, u32);
s32 strlen_001284F0(const char *);
char *strncpy_00128990(char *, const char *, u32);
extern s32 D_0042821C;
typedef struct Record {
    char name[0x10];
    s32 field10;
    s32 field14;
    s32 field18;
    u32 priority;
    s32 field20;
    struct Record *next;
    struct Record *prev;
    char rest[0x84];
} Record;
extern Record D_004C7230[];
extern Record *D_004D2230[];
extern u8 D_004D2654[];
extern Record D_004D26E0;

Record *register_priority_ordered_record(u32 arg0, const char *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 index;
    Record *record;
    Record *cursor;
    index = D_0042821C;
    while (D_004D2230[index] != 0) {
        index += 1;
        if (index >= 0x100) {
            index = 0;
        }
    }
    record = &D_004C7230[index];
    D_004D2230[index] = record;
    memset_00125858(record, 0, 0xB0);
    cursor = *(Record **)D_004D2654;
    if (cursor != &D_004D26E0) {
loop:
        if (arg0 >= cursor->priority) {
            cursor = cursor->next;
            if (cursor != &D_004D26E0) {
                goto loop;
            }
        }
    }
    D_0042821C += 1;
    cursor->prev->next = record;
    record->prev = cursor->prev;
    record->next = cursor;
    cursor->prev = record;
    strncpy_00128990(record->name, arg1, strlen_001284F0(arg1));
    record->field10 = arg2;
    record->field14 = arg3;
    record->field18 = arg4;
    record->priority = arg0;
    return record;
}
