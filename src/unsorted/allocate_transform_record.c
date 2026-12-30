#include "m2c_prelude.h"

typedef struct Record {
    u8 field00[0xC];
    volatile u32 field0c;
    u8 field10[0xC];
    volatile u32 field1c;
    u8 field20[0x28];
    struct Record *volatile previous;
    struct Record *next;
} Record;

extern void *memset_00125858(void *, s32, u32);
extern volatile s32 D_00427F28;
extern Record *D_00427F2C;
extern Record *volatile D_00427F30;
extern Record *D_00435160[];

Record *allocate_transform_record(void)
{
    Record *record = D_00435160[D_00427F28];
    ++D_00427F28;
    memset_00125858(record, 0, 0x50);
    record->field0c = 0x3F800000u;
    record->field1c = 0x3F800000u;
    record->next = 0;
    record->previous = D_00427F30;
    if (D_00427F30 != 0) {
        D_00427F30->next = record;
    }
    D_00427F30 = record;
    if (record->previous == 0) {
        D_00427F2C = record;
    }
    return record;
}
