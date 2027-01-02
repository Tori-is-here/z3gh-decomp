#include "m2c_prelude.h"

typedef struct Record {
    u8 unknown_00[0x22];
    s16 values[36];
} Record;

extern const s16 D_004270A0[3][36];
extern s32 func_003005A0(Record *, s64);

/* Looks for the preset with the same values as the record, and fills the record from it. */
s32 func_00300710(Record *record)
{
    s32 is_same;
    s64 found;
    s64 i;
    s64 j;

    found = -1;
    for (i = 0; i < 3; i++) {
        is_same = 1;
        for (j = 0; j < 36; j++) {
            if (record->values[(s32)j] != D_004270A0[(s32)i][(s32)j]) {
                is_same = 0;
                break;
            }
        }
        if (is_same) {
            found = i;
            break;
        }
    }
    if (found < 0)
        return -1;
    func_003005A0(record, found);
    return 0;
}
