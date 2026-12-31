#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x30];
    f32 unknown_30;
    f32 time;
    f32 end;
    f32 start;
} Task;

typedef struct Timer {
    f32 unknown_00;
    f32 time;
    f32 end;
    f32 start;
} Timer;

extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void retire_tcb_record(void *);
extern void func_0024AEA0(u8 *, f32, f32);

static inline f32 get_frame_time(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline s32 is_paused(void)
{
    if (g_render_data_base != 0)
        return *(s32 *)(g_render_data_base + 0x892C);
    return 0;
}

void func_00261D50(u8 *task)
{
    Timer *timer = (Timer *)(task + 0x30);

    if (is_paused() == 0) {
        if (timer->end != -1.0f) {
            timer->time += get_frame_time();
            if (timer->time >= timer->end)
                retire_tcb_record(task);
        }
        if (timer->time >= timer->start)
            func_0024AEA0(*(u8 **)(g_render_data_base + 0x8974), timer->time - timer->start,
                          timer->end - timer->start);
    }
}
