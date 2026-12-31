#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Action {
    u8 unknown_00[0xA];
    u8 rank, flags;
    u8 unknown_0C[0x1A];
    u16 price;
} Action;

typedef struct Item {
    s32 id, action, price;
    s16 rank, unknown_0E;
    s32 flags;
} Item;

typedef struct Clock {
    s32 frame;
    u8 unknown_04[0x2C];
} Clock;

typedef struct Shop {
    u8 unknown_000[0x50];
    s32 save;
    u8 *owned;
    s32 groups;
    u8 unknown_05C[0x10];
    s32 slot_count;
    u8 unknown_070[4];
    s32 result;
    u8 unknown_078[4];
    Item slots[16];
    u8 unknown_1BC[0x20];
    Clock clocks[10];
    s32 frame;
} Shop;

typedef struct Save {
    u64 characters;
    u8 unknown_08[4];
    s32 battles;
    u8 unknown_10[0xD6B0];
} Save;

typedef struct Progress {
    u8 unknown_0000[0xA1];
    s8 is_cleared[2];
    u8 unknown_00A3[0xD61D];
} Progress;

typedef struct Offer {
    s8 count;
    s8 kinds;
    s8 is_any;
    s8 unknown_03;
} Offer;

extern Progress D_00543C90[];
extern Save D_00543D20[];
extern Shop *D_004283A8;
extern void *memset(void *, s32, u32);
extern s32 func_00277A00(void);
extern s32 func_00277B20(s32, s32, s32);
extern s32 D_0040BE50[];
extern Action D_00496120[];
extern void func_00278AC0(void);
extern s32 func_00289170(void);
extern void func_002891A0(void);
extern s32 func_00271470(s32);
extern void func_0027A4A0();

static inline void set_sort_key(Item *entry, s32 index, s32 *keys)
{
    s32 rank;
    if (entry->id == 0x242) {
        keys[index] = index | 0x40000000;
    } else {
        rank = (D_00496120[entry->action].rank & 3) << 28;
        keys[index] = (entry->id & 0x3FF) | (rank | ((((u32)(entry->price / 100)) & 0x7FFFF) << 10));
    }
}

static inline void clear_item(Item *items, s32 index)
{
    items[index].id = 0;
    items[index].action = 0;
}

static void func_002775F0(void)
{
    s32 i;
    Item item;
    s32 key;
    s32 lowest;
    Item *entry;
    s32 j;
    s32 keys[16];
    s32 count = 0;
    entry = D_004283A8->slots;
    for (i = 15; i >= 0; i--) {
        if (entry[i].action == 0) {
            for (j = i; j < 15; j++) {
                entry[j].id = entry[j + 1].id;
                entry[j].action = entry[j + 1].action;
                entry[j].price = entry[j + 1].price;
                entry[j].rank = entry[j + 1].rank;
                entry[j].unknown_0E = entry[j + 1].unknown_0E;
                entry[j].flags = entry[j + 1].flags;
            }

            clear_item(entry, j);
        } else {
            count++;
        }
    }

    D_004283A8->slot_count = count;
    entry = D_004283A8->slots;
    for (i = 0; i < count; i++, entry++) {
        set_sort_key(entry, i, keys);
    }

    entry = D_004283A8->slots;
    for (i = 0; i < count - 1; i++) {
        lowest = i;
        key = keys[i];
        for (j = i + 1; j < count; j++) {
            if (keys[j] < key) {
                lowest = j;
                key = keys[j];
            }
        }

        if (lowest != i) {
            item.id = entry[i].id;
            item.action = entry[i].action;
            item.price = entry[i].price;
            item.rank = entry[i].rank;
            item.unknown_0E = entry[i].unknown_0E;
            item.flags = entry[i].flags;
            entry[i].id = entry[lowest].id;
            entry[i].action = entry[lowest].action;
            entry[i].price = entry[lowest].price;
            entry[i].rank = entry[lowest].rank;
            entry[i].unknown_0E = entry[lowest].unknown_0E;
            entry[i].flags = entry[lowest].flags;
            entry[lowest].id = item.id;
            entry[lowest].action = item.action;
            entry[lowest].price = item.price;
            entry[lowest].rank = item.rank;
            entry[lowest].unknown_0E = item.unknown_0E;
            entry[lowest].flags = item.flags;
            key = keys[i];
            keys[i] = keys[lowest];
            keys[lowest] = key;
        }
    }
}

/* Static in the original: the callers rely on the registers that it leaves alone. */
static void func_002778B0(Item *item, s32 number)
{
    Action *action;

    item->action = number;
    action = &D_00496120[number];
    if (item->id != 0x242) {
        if (action->price == 0)
            item->price = D_0040BE50[action->rank >> 4];
        else
            item->price = action->price * 100;
        item->rank = D_00496120[number].rank & 3;
    } else {
        item->price = 5000;
        item->rank = -1;
    }
    switch (D_004283A8->owned[number]) {
    case 0:
        item->flags &= ~4;
        item->flags |= 2;
        break;
    case 1:
        if (action->flags & 8) {
            item->flags &= ~2;
            item->flags |= 4;
            break;
        }
    default:
        item->flags &= ~6;
        break;
    }
    if (item->id == 0x242)
        item->flags &= ~6;
}

/* Fills the skill shop with random capsules and with the special ones that the player has earned. */
s32 func_002780A0(void)
{
    Offer offers[4] = {{3, 1, 0}, {3, 2, 0}, {3, 4, 0}, {1, 7, 1}};
    u8 *owned;
    s32 groups;
    Item *slot;
    Offer *offer;
    s32 i;
    s32 count;
    s32 capsule;
    s32 battles;
    s8 *is_cleared;
    s32 result;

    memset(D_004283A8->slots, 0, sizeof(D_004283A8->slots));
    owned = D_004283A8->owned;
    groups = 1;
    if (owned[0x1FC])
        groups |= 1;
    if (owned[0x1FD])
        groups |= 2;
    if (owned[0x1FE])
        groups |= 4;
    if (owned[0x1FF])
        groups |= 8;
    D_004283A8->groups = groups;
    offer = offers;
    slot = D_004283A8->slots;
    for (i = 0; i < 4; i++, offer++) {
        for (count = offer->count; count > 0; count--) {
            capsule = func_00277B20(offer->kinds, groups, offer->is_any);
            if (!offer->is_any)
                slot->id = capsule;
            else
                slot->id = 0x242;
            slot->flags = 0;
            func_002778B0(slot, capsule);
            slot++;
        }
    }
    capsule = result = func_00277A00();
    if (capsule > 0) {
        slot->flags = 0;
        slot->id = capsule;
        func_002778B0(slot, capsule);
        slot++;
    }
    battles = D_00543D20[D_004283A8->save].battles;
    if (!owned[0x1FD] && battles >= 150) {
        slot->id = 0x1FD;
        slot->flags = 0;
        func_002778B0(slot, 0x1FD);
        D_004283A8->slot_count++;
        slot++;
    } else if (!owned[0x1FE] && owned[0x1FD] && battles >= 1000) {
        slot->id = 0x1FE;
        slot->flags = 0;
        func_002778B0(slot, 0x1FE);
        D_004283A8->slot_count++;
        slot++;
    } else if (!owned[0x1FF] && owned[0x1FE] && battles >= 2500) {
        slot->id = 0x1FF;
        slot->flags = 0;
        func_002778B0(slot, 0x1FF);
        D_004283A8->slot_count++;
        slot++;
    }
    count = 0;
    for (i = 0x1C9; i <= 0x1EE; i++) {
        if (owned[i])
            count++;
    }
    is_cleared = D_00543C90[D_004283A8->save].is_cleared;
    if (!owned[0x201] && is_cleared[0] && count >= 16) {
        slot->id = 0x201;
        slot->flags = 0;
        func_002778B0(slot, 0x201);
        D_004283A8->slot_count++;
        slot++;
    } else if (!owned[0x202] && is_cleared[1] && count >= 32) {
        slot->id = 0x202;
        slot->flags = 0;
        func_002778B0(slot, 0x202);
        D_004283A8->slot_count++;
        slot++;
    }
    if (!owned[0x210]) {
        slot->id = 0x210;
        slot->flags = 0;
        func_002778B0(slot, 0x210);
        D_004283A8->slot_count++;
        slot++;
    }
    func_002775F0();
    return result;
}

void func_002794E0(void *task)
{
    s32 i;

    D_004283A8->clocks[0].frame++;
    D_004283A8->clocks[1].frame++;
    D_004283A8->clocks[2].frame++;
    D_004283A8->clocks[3].frame++;
    D_004283A8->clocks[4].frame++;
    D_004283A8->clocks[5].frame++;
    D_004283A8->frame++;
    func_00278AC0();
    if (func_00289170() == 5)
        D_004283A8->result = func_00271470(D_004283A8->save);
    if (func_00289170() == 8) {
        for (i = 0; i < D_004283A8->slot_count; i++) {
            Item *item = &D_004283A8->slots[i];

            if (!(item->flags & 1))
                func_002778B0(item, item->action);
        }
        set_task_callback(task, func_0027A4A0);
        func_002891A0();
    }
}
