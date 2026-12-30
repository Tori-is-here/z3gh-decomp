#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
typedef struct Table { u8 unknown_00[0x34]; s32 slots[2][4]; } Table;
extern Table *D_00427A64;
extern void func_00256A20();
extern void func_001EAB80(void *);
extern void retire_tcb_record(void *);
typedef union Vector { u128 align; f32 lane[4]; } Vector;
typedef struct Hit { Vector position, previous; f32 size; s32 unknown_24; void (*callback)(); void *work; s16 kind; s16 unknown_32; s8 target; s8 owner; s16 number; u32 flags; u8 payload[4]; } Hit;
typedef struct Work { s32 unknown_00; s16 flags; s16 number; u8 *character; u8 *setup; s32 unknown_10; s32 kind; s32 slot; s32 unknown_1C; f32 position[4]; f32 velocity[4]; } Work;
static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}
static inline s32 frozen_side(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) && *(f32 *)(render + 0x895C) > 0.0f ? *(s8 *)(render + 0x8AF3) : -1;
}
static inline s32 has_no_event(u8 *render)
{
    s32 event = *(s16 *)(render + 0x8984) != 0;
    return !event;
}
static inline s32 is_frozen(u8 *render, s32 side)
{
    return side == frozen_side(render) && has_no_event(render);
}
static inline s32 is_halted(s32 side)
{
    u8 *render = g_render_data_base;
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C) != 0 || is_frozen(render, side);
    else
        halted = 0;
    return halted;
}
void func_0024E120(u8 *task)
{
    Work *work = (Work *)(task + 0x30);
    u8 *character = work->character;
    s32 side = *(s32 *)(character + 0x1350);

    if (is_halted(side))
        return;
    if (work->flags & 0x1000)
        vu_add(work->position, work->position, work->velocity);
    if (work->flags & 0x800) {
        Hit hit;

        vu_copy(&hit.position, work->position);
        vu_subtract(&hit.previous, work->position, work->velocity);
        hit.number = work->number;
        hit.size = *(f32 *)(work->setup + 0xCC);
        hit.callback = func_00256A20;
        hit.work = work;
        hit.kind = work->kind;
        hit.unknown_32 = 0;
        hit.target = *(s32 *)(*(u8 **)(character + 0x1354) + 0x1350);
        hit.owner = *(s32 *)(character + 0x1350);
        hit.flags = work->flags & 0x400 ? 1 : 0;
        hit.flags |= 4;
        func_001EAB80(&hit);
        work->flags &= ~0x400;
    } else {
        retire_tcb_record(task);
        D_00427A64->slots[side][work->slot] = 0;
    }
}
