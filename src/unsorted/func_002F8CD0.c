#include "m2c_prelude.h"

typedef struct Record {
    s8 is_used;
    u8 unknown_01[2];
    s8 number;
    u8 unknown_04[0x26];
} Record;

typedef struct Save {
    u8 unknown_00000[0x2B5E4];
    s16 record_count;
    Record records[30];
} Save;

typedef struct Menu {
    u8 unknown_00[0xE];
    s16 count;
    u8 unknown_10[4];
    s16 cursor;
    s16 top;
} Menu;

extern Save D_0046A5B0;
extern void *memcpy(void *, const void *, u32);

static inline void swap_records(Record *first, Record *second)
{
    Record record;
    memcpy(&record, first, sizeof(Record));
    memcpy(first, second, sizeof(Record));
    memcpy(second, &record, sizeof(Record));
}

/* Adds a record, sorts the list, counts it and corrects the cursor. */
s32 func_002F8CD0(Menu *menu, Record *record)
{
    s32 result;
    s16 count;
    Record *second;
    s32 l;
    s32 i;
    s32 j;
    Record *first;
    s32 is_added;
    s32 n;
    is_added = 0;
    if (record != NULL) {
        first = D_0046A5B0.records;
        for (n = 0; n < 30; n++, first++) {
            if (first->is_used == 0) {
                memcpy(first, record, sizeof(Record));
                is_added = 1;
                first->is_used = is_added;
                break;
            }
        }
        if ((s16)is_added == 0)
            return -1;
    }
    for (i = 0; i < 29; i++) {
        first = &D_0046A5B0.records[i];
        for (j = i + 1; j < 30; j++) {
            result = 0;
            second = &D_0046A5B0.records[j];
            if (first->is_used == 0)
                result = 1;
            if (second->is_used == 0)
                result = 0;
            if (first->is_used != 0 && second->is_used != 0 && first->number > second->number)
                result = 1;
            if (result)
                swap_records(first, second);
        }
    }
    count = 0;
    for (l = 0; l < 30; l++) {
        first = &D_0046A5B0.records[l];
        if (first->is_used)
            count++;
    }
    menu->count = count;
    D_0046A5B0.record_count = count;
    if (menu->count - menu->top < 8) {
        menu->top = menu->count - 8;
        if (menu->top < 0)
            menu->top = 0;
    }
    if (menu->cursor >= count) {
        menu->cursor = count - 1;
        if (count == 0)
            menu->cursor = 0;
    }
    return 0;
}
