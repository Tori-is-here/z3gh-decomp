#include "m2c_prelude.h"

typedef struct Slot {
    u8 unknown_0000[0x80];
    u8 unknown_0080[0x1167];
    s8 flags[9];
    u8 state[0x10];
    s32 active;
    u8 unknown_1284[0xC];
} Slot;
typedef struct Counters { s8 flags[8]; s32 total; } Counters;
typedef struct Values { s16 values[7]; } Values;
typedef struct Tables { u8 unknown_00[0x44]; Values values[38]; Counters counters[1]; } Tables;
typedef struct Owner { u8 unknown_00[8]; Tables *tables; s16 slot; } Owner;
extern u8 D_0049C020[][0x1210];
extern void func_002AFED0(void *);
void func_0031B1E0(Owner *owner)
{
    Counters *counters;
    Tables *tables;
    s16 *values;
    u8 *base;
    s32 slot;
    tables = owner->tables;
    slot = owner->slot;
    counters = &tables->counters[slot];
    values = tables->values[slot].values;
    counters->flags[0] = 0;
    counters->flags[1] = 0;
    counters->flags[2] = 0;
    counters->flags[3] = 0;
    counters->flags[4] = 0;
    counters->flags[5] = 0;
    counters->flags[6] = 0;
    counters->flags[7] = 0;
    counters->total = 0;
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
    values[4] = 0;
    values[5] = 0;
    values[6] = 0;
    base = D_0049C020[owner->slot] + 0x80;
    base[0x11E7] = 0;
    base[0x11E8] = 0;
    base[0x11E9] = 0;
    base[0x11EA] = 0;
    base[0x11EB] = 0;
    base[0x11EC] = 0;
    base[0x11ED] = 0;
    base[0x11EE] = 0;
    func_002AFED0(base + 0x11F0);
    *(s32 *)(base + 0x1200) = 0;
}
