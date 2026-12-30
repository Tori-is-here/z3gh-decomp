#include "m2c_prelude.h"

extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_0024CCB0(s32, u8 *, s32);
typedef struct Work { u8 unknown_00[0x34]; s32 limit; s32 frame; u8 unknown_3C[4]; s32 event; s16 effect; } Work;
typedef struct Task { u8 unknown_00[0x1C]; s16 side; s16 mode; Work work; } Task;
static inline s32 is_halted(u8 *render)
{
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C);
    else
        halted = 0;
    return halted;
}
static inline s32 is_running(u8 *render)
{
    if (*(f32 *)(render + 0x895C) <= 0.0f)
        return 0;
    return 1;
}
static inline s32 is_over(u8 *render)
{
    return *(f32 *)(render + 0x895C) <= 0.0f;
}
static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}
static inline s32 is_frozen(u8 *render)
{
    s32 frozen;
    if (render)
        frozen = is_timed(render);
    else
        frozen = 0;
    return frozen;
}
static inline s32 frozen_side(u8 *render)
{
    s32 side;
    if (render)
        side = is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
    else
        side = -1;
    return side;
}
static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}
void func_002142D0(Task *task)
{
    Work *work = &task->work;
    u8 *render = g_render_data_base;
    u8 *character = g_render_data_base + task->side * 0x2030 + 0x830;

    if (is_halted(render))
        return;
    if (is_frozen(render) && task->side == frozen_side(render))
        return;
    if (work->limit > work->frame) {
        work->frame += frame_step();
    } else {
        switch (task->mode) {
        case 2:
            func_0024CCB0(work->effect, character, work->event);
            break;
        case 1:
            break;
        case 0x400:
            func_0024CCB0(work->effect, character, work->event);
            break;
        }
        work->frame = 0;
    }
}
