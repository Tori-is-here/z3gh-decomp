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
    s16 rank;
    s32 flags;
} Item;

typedef struct Clock {
    s32 frame;
    u8 unknown_04[0x2C];
} Clock;

typedef struct Scene {
    u8 unknown_000[0x50];
    s32 unknown_050;
    u8 *owned;
    u8 unknown_058[0x14];
    s32 count;
    u8 unknown_070[4];
    s32 result;
    u8 unknown_078[4];
    Item items[15];
    u8 unknown_1A8[0x34];
    Clock clocks[10];
    s32 frame;
} Scene;

extern Scene *D_004283A8;
extern s32 D_0040BE50[];
extern Action D_00496120[];
extern void func_00278AC0(void);
extern s32 func_00289170(void);
extern void func_002891A0(void);
extern s32 func_00271470(s32);
extern void func_0027A4A0();

/* Static in the original: func_002794E0 relies on the registers that it leaves alone. */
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
        D_004283A8->result = func_00271470(D_004283A8->unknown_050);
    if (func_00289170() == 8) {
        for (i = 0; i < D_004283A8->count; i++) {
            Item *item = &D_004283A8->items[i];

            if (!(item->flags & 1))
                func_002778B0(item, item->action);
        }
        set_task_callback(task, func_0027A4A0);
        func_002891A0();
    }
}
