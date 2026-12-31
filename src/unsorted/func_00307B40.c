#include "m2c_prelude.h"

typedef struct Pair {
    s32 on;
    s32 off;
} Pair;

typedef struct Slot {
    s32 kind;
    s32 unknown_04;
    s32 frame;
    u8 unknown_0C[0x24];
} Slot;

typedef struct Work {
    u8 unknown_000[0x19C];
    Slot slots[4];
} Work;

extern Work *D_00428554;
extern s32 func_0030B010(s32);

static inline void change(Slot *slot, s32 kind)
{
    slot->kind = kind;
    if (slot->frame <= 10)
        slot->frame = 10 - slot->frame;
    else
        slot->frame = 0;
}

void func_00307B40(void)
{
    Pair pairs[4] = {{10, 6}, {12, 8}, {11, 7}, {13, 9}};
    Slot *slot = D_00428554->slots;
    s32 i;

    for (i = 0; i < 4; i++, slot++) {
        if (slot->kind == pairs[i].on) {
            if (func_0030B010(i) != 0)
                change(slot, pairs[i].off);
        } else {
            if (func_0030B010(i) == 0)
                change(slot, pairs[i].on);
        }
    }
}
