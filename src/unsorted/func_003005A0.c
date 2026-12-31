#include "m2c_prelude.h"

typedef struct Record {
    s16 values[10];
    s16 last[7];
    u8 unknown_22[0x48];
} Record;

typedef struct Entry {
    s16 value;
    u8 unknown_02[0x68];
} Entry;

typedef struct LastEntry {
    s16 values[7];
    u8 unknown_0E[0x5C];
} LastEntry;

extern const LastEntry D_00427194[];
extern const Entry D_00427180[];
extern const Entry D_00427182[];
extern const Entry D_00427184[];
extern const Entry D_00427186[];
extern const Entry D_00427188[];
extern const Entry D_0042718A[];
extern const Entry D_0042718C[];
extern const Entry D_0042718E[];
extern const Entry D_00427190[];
extern const Entry D_00427192[];

extern s8 D_0046A670[];

/* Copies a record out of a table and marks one of three entries as used. */
s32 func_003005A0(Record *out, s64 index)
{
    const LastEntry *last;

    out->values[0] = D_00427180[index].value;
    out->values[1] = D_00427182[index].value;
    out->values[2] = D_00427184[index].value;
    out->values[3] = D_00427186[index].value;
    out->values[4] = D_00427188[index].value;
    out->values[5] = D_0042718A[index].value;
    out->values[6] = D_0042718C[index].value;
    out->values[7] = D_0042718E[index].value;
    out->values[8] = D_00427190[index].value;
    out->values[9] = D_00427192[index].value;
    last = &D_00427194[index];
    out->last[0] = last->values[0];
    out->last[1] = last->values[1];
    out->last[2] = last->values[2];
    out->last[3] = last->values[3];
    out->last[4] = last->values[4];
    out->last[5] = last->values[5];
    out->last[6] = last->values[6];

    switch (index) {
    case 0:
        D_0046A670[0] = 1;
        break;
    case 1:
        D_0046A670[1] = 1;
        break;
    case 2:
        D_0046A670[2] = 1;
        break;
    }
    return 0;
}
