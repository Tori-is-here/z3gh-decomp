#include "m2c_prelude.h"

typedef struct Record {
    u64 character_mask;
    s16 unknown_08;
    u8 flags;
    u8 unknown_0B[0x1D];
} Record;

typedef struct Slot {
    s32 state;
    s32 unknown_04;
    s32 time;
    u8 unknown_0C[0x24];
} Slot;

typedef struct Task {
    u8 unknown_00[0x30];
    s32 work[7];
} Task;

typedef struct State {
    u8 unknown_000[0x18];
    Task *tasks[2];
    u8 unknown_020[0x20];
    s32 owner;
    s32 unknown_044;
    s32 second;
    s32 first;
    s32 unknown_050;
    u8 *owned;
    s32 count;
    s32 first_item;
    s32 last_item;
    u8 unknown_064[0x10];
    s32 unknown_074;
    u8 unknown_078[0x2C];
    Slot slots[3];
    s16 items[596];
    s32 group_start[48];
    s32 kind_start[48];
} State;

extern State *D_0042839C;
extern char D_00422AC0[];
extern char D_00422AD0[];
extern void func_00276850();
extern Record D_00496120[];
extern Task *register_tcb(void *, s32, s32, s32, s32, const char *);
extern void *memset(void *, s32, u32);

/* Static in the original: func_00276D50 relies on the registers that it leaves alone. */
static void func_002742B0(void)
{
    u64 mask;
    s32 kind;
    u8 *owned;
    u8 *mark;
    s32 group;
    s32 count;
    Record *record;
    s32 item;

    owned = D_0042839C->owned;
    count = 0;
    for (group = 0; group < 0x2D; group++) {
        D_0042839C->group_start[group] = -1;
        mask = (u64)1 << group;
        for (mark = owned + 1, record = &D_00496120[1], item = 1; item < 0x253; item++, mark++, record++) {
            if (record->character_mask == mask && (record->flags & 3) == 0 && *mark != 0) {
                if (D_0042839C->group_start[group] == -1)
                    D_0042839C->group_start[group] = count;
                D_0042839C->items[count] = item;
                count++;
            }
        }
    }
    for (kind = 1; group < 0x30; kind++, group++) {
        D_0042839C->group_start[group] = -1;
        for (mark = owned + 1, record = &D_00496120[1], item = 1; item < 0x253; item++, mark++, record++) {
            if ((record->flags & 3) == kind && *mark > 0) {
                if (D_0042839C->group_start[group] == -1) {
                    D_0042839C->group_start[group] = count;
                    D_0042839C->kind_start[group] = count;
                }
                D_0042839C->items[count] = item;
                count++;
            }
        }
    }
    D_0042839C->last_item = D_0042839C->items[count - 1];
    D_0042839C->first_item = D_0042839C->items[0];
    D_0042839C->count = count;
}

/* Starts the tasks of a list, notes how many entries to show and sets up its three animations. */
s32 func_00276D50(s32 owner, s32 first, s32 second)
{
    s32 *work;
    Slot *slot;

    D_0042839C->tasks[0] = register_tcb(func_00276850, 0, 0x3200, 0x200, 8, D_00422AC0);
    D_0042839C->tasks[1] = register_tcb(NULL, 0, 0x3200, 0x200, 8, D_00422AD0);
    work = D_0042839C->tasks[0]->work;
    memset(work, 0, sizeof(D_0042839C->tasks[0]->work));
    work[0] = 60;
    D_0042839C->owner = owner;
    D_0042839C->second = second;
    D_0042839C->first = first;
    func_002742B0();
    D_0042839C->unknown_074 = 0;
    slot = &D_0042839C->slots[0];
    if (first > 0) {
        slot->state = 2;
    } else {
        slot->state = 3;
        slot->time = 10000;
    }
    slot = &D_0042839C->slots[1];
    if (first + second + 9 < D_0042839C->count) {
        slot->state = 4;
    } else {
        slot->state = 5;
        slot->time = 10000;
    }
    slot = &D_0042839C->slots[2];
    slot->state = 8;
}
