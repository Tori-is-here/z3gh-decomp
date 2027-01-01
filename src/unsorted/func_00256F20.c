#include "m2c_prelude.h"

typedef struct Move {
    u8 unknown_00[0x10];
    s16 kind;
} Move;

typedef struct Context {
    u8 unknown_00[0xC];
    Move *move;
} Context;

typedef struct Instance {
    u8 unknown_00[0x1C];
    s16 side;
    Context context;
} Instance;

typedef struct Slot {
    u8 unknown_00[0x18];
    s32 is_done;
    u8 unknown_1C[0x464];
} Slot;

typedef struct Slots {
    u8 unknown_00[0x10];
    Slot slots[2];
} Slots;

extern s32 (*D_004090B0[])(Context *);
extern Slots *D_00427A5C;
extern u8 *g_render_data_base;
extern void func_002176E0(Instance *);

static inline s32 frozen_side(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f ? *(s8 *)(render + 0x8AF3) : -1;
}

static inline s32 has_no_event(u8 *render)
{
    return (s32) !(*(s16 *)(render + 0x8984) != 0);
}

static inline s32 is_frozen(u8 *render, s32 side)
{
    return side == frozen_side(render) && has_no_event(render);
}

static inline s32 is_stopped(s32 side, u8 *render)
{
    s32 stopped;
    if (render)
        stopped = *(s32 *)(render + 0x892C) != 0 || is_frozen(render, side);
    else
        stopped = 0;
    return stopped;
}

/* Runs the function for the kind of a move, unless the battle stands still, and removes the
 * instance when it is over. */
void func_00256F20(Instance *instance)
{
    Context *context = &instance->context;
    Slot *slot = D_00427A5C->slots + instance->side;
    s32 (*update)(Context *) = D_004090B0[context->move->kind];
    s32 side = instance->side;
    u8 *render = g_render_data_base;

    if (!is_stopped(side, render)) {
        if (slot->is_done == 0) {
            if (update(context))
                func_002176E0(instance);
        } else {
            func_002176E0(instance);
            slot->is_done = 0;
        }
    }
}
