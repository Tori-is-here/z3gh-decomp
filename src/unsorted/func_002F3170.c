#include "m2c_prelude.h"

typedef struct Record {
    s16 used;
    s8 version;
    s8 slot;
    u8 unknown_004[0xC];
    s64 blocks[4];
    s32 unknown_030;
    s64 unknown_038;
    u16 unknown_040;
    u8 unknown_042[0x3DE];
    u8 unknown_420[0x26];
} Record;

typedef struct Save {
    u8 unknown_0000[0x30];
    s64 blocks[4];
    s32 unknown_0050;
    u8 unknown_0054[0x3C];
    s64 unknown_0090;
    u8 unknown_0098[0xC];
    u16 unknown_00A4;
    u8 unknown_00A6[0xD61A];
} Save;

extern Save D_00543C90[2];
extern u8 D_00427D28;
extern s32 D_004283D8[2];
extern void func_002F24E0(Record *, s16, s16, Save *);
extern void func_002F2620(Record *);
extern void func_002F2780(Record *, s16, s16);
extern void func_002F2940(Record *, s16, s16);
extern void func_002F2A70(Record *, s16, s16, Save *);
extern void *memset(void *, s32, u32);

static inline s32 get_state(s16 card)
{
    return D_004283D8[card] & 0x7FFF;
}

static inline void load_from_card(Record *record, s16 second, s32 first, s16 version, s16 slot)
{
    if (get_state(first) == 4)
        func_002F2A70(record, version, slot, &D_00543C90[first]);
    else if (get_state(second) == 4)
        func_002F2A70(record, version, slot, &D_00543C90[second]);
    else {
        if (version == 3) {
            Save *save = &D_00543C90[first];
            s32 is_old;
            if (!record->used)
                is_old = 1;
            else if (!(record->version == version && record->slot == slot &&
                       record->blocks[0] == save->blocks[0] && record->blocks[1] == save->blocks[1] &&
                       record->blocks[2] == save->blocks[2] && record->blocks[3] == save->blocks[3] &&
                       record->unknown_030 == save->unknown_0050))
                is_old = 1;
            else
                is_old = 0;
            if (!is_old)
                return;
        }
        func_002F2940(record, version, slot);
    }
}

static inline void load_all(Record *record, s16 second, s32 first, s16 version, s16 slot)
{
    if (get_state(first) == 4)
        func_002F24E0(record, version, slot, &D_00543C90[first]);
    else if (get_state(second) == 4)
        func_002F24E0(record, version, slot, &D_00543C90[second]);
    else
        func_002F2780(record, version, slot);
}

/* Checks a memory card record and loads it according to its version. */
void func_002F3170(Record *record, s16 version, s16 slot, s32 side)
{
    s16 is_new = 0;
    s16 kind = version;
    s16 second;
    s32 first;
    switch (kind) {
    case 3:
        is_new = 1;
        if (D_00427D28 <= 1)
            func_002F2780(record, kind, slot);
        else {
            first = side ? 1 : 0;
            second = 1 ^ first;
            load_from_card(record, second, first, kind, slot);
        }
        break;
    case 2:
    case 4:
        first = side ? 1 : 0;
        second = 1 ^ first;
        load_from_card(record, second, first, kind, slot);
        break;
    case 6:
        switch (slot) {
        case 1:
        case 2:
            func_002F2780(record, kind, slot);
            break;
        case 0:
        case 3:
            first = side ? 1 : 0;
            second = 1 ^ first;
            load_all(record, second, first, kind, slot);
            break;
        }
        break;
    case 0: {
        s16 index = side;
        record->used = 0;
        record->version = 0;
        record->slot = 0;
        *(u128 *)&record->blocks[0] = 0;
        *(u128 *)&record->blocks[2] = 0;
        record->unknown_030 = 0;
        record->unknown_038 = D_00543C90[index].unknown_0090;
        record->unknown_040 = D_00543C90[index].unknown_00A4;
        break;
    }
    case 1:
        is_new = 1;
        func_002F2620(record);
        break;
    case 5:
        func_002F2780(record, kind, slot);
        break;
    }
    if (is_new)
        memset(record->unknown_420, 0, sizeof(record->unknown_420));
}
