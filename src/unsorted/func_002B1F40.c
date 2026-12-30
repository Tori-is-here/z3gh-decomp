#include "m2c_prelude.h"

typedef struct Item { u8 unknown_00[0x14]; s32 flags; u8 unknown_18[8]; f32 time; u8 unknown_24[0x2C]; f32 size[4]; f32 low[4]; f32 high[4]; f32 position[4]; u8 unknown_90[0x20]; f32 target[4]; u8 unknown_C0[0x10]; } Item;
typedef struct Owner { s32 slot; s32 unknown_04[2]; s32 state; } Owner;
typedef struct Script { Owner *owner; s32 unknown_04[3]; s32 waiting; } Script;
typedef struct Command { u8 unknown_00[0x2C]; s32 *arguments; } Command;
extern Item D_005710B0[][2];
extern f32 D_004284C0;
static inline void vu_blend(void *out, void *a, void *b, f32 t)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        mfc1 v0, t
        nop
        qmtc2.ni v0, vf3
        vsub.xyzw vf2, vf2, vf1
        vaddax.xyzw ACC, vf1, vf0x
        vmaddx.xyzw vf2, vf2, vf3x
        sqc2 vf2, 0(out)
    }
}
s32 func_002B1F40(Script *script, Command *command)
{
    s32 *arguments = command->arguments;
    Owner *owner = script->owner;
    Item *item = &D_005710B0[owner->slot][arguments[4]];
    f32 left;
    f32 rate;

    left = item->time;
    if (left <= 0.0f) {
        script->waiting = 0;
        return 1;
    }
    rate = 1.0f / left;
    if (!(rate < 1.0f))
        rate = 1.0f;
    if (owner->state != 3)
        item->time = left - D_004284C0;
    else
        rate = 0.0f;
    vu_blend(item->position, item->position, item->target, rate);
    if (item->flags & 1) {
        item->low[0] = item->position[0] - 0.5f * item->size[0];
        item->high[0] = item->position[0] + 0.5f * item->size[0];
    } else {
        item->low[0] = item->position[0];
        item->high[0] = item->position[0] + item->size[0];
    }
    if (item->flags & 2) {
        item->low[1] = item->position[1] - 0.5f * item->size[1];
        item->high[1] = item->position[1] + 0.5f * item->size[1];
    } else {
        item->low[1] = item->position[1];
        item->high[1] = item->position[1] + item->size[1];
    }
    return 3;
}
