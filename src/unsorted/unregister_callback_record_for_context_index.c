#include "m2c_prelude.h"

typedef struct ContextRecord { u8 data[0x20]; } ContextRecord;
typedef struct ContextDescriptor {
    u32 reserved_00[3];
    ContextRecord *records;
    u32 reserved_10[5];
} ContextDescriptor;
typedef struct Rec {
    char reserved_00[0x10];
    s32 word_10;
    char reserved_14[0x10];
    struct Rec *next;
    struct Rec *prev;
} Rec;

extern ContextDescriptor *D_004D27D4[];
extern ContextRecord *D_004D27DC[];
extern s32 D_004D27E0[];
extern Rec D_004D2630, D_004D26E0;
extern Rec *D_004D2230[];
extern s32 D_0042821C;

void unregister_callback_record_for_context_index(u32 active_context_selector,
                                                   u32 record_index)
{
    ContextDescriptor *descriptor = &D_004D27D4[0][D_004D27E0[0]];
    ContextRecord *context_record;
    Rec *record;

    switch (active_context_selector) {
        case 0:
            context_record = &D_004D27DC[0][record_index];
            break;
        default:
            context_record = &descriptor->records[record_index];
            break;
    }

    for (record = &D_004D2630; record != &D_004D26E0; record = record->next) {
        if (record->word_10 == (s32)(u32)context_record) {
            s32 i;
            Rec **slot = D_004D2230;
            for (i = 0; i < 0x100; ++i, ++slot) {
                if (*slot == record) {
                    record->prev->next = record->next;
                    record->next->prev = record->prev;
                    D_004D2230[i] = 0;
                    --D_0042821C;
                    return;
                }
            }
            return;
        }
    }
}
