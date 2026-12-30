#include "m2c_prelude.h"

typedef struct Work { u8 unknown_00[8]; u8 *node; u8 unknown_0C[2]; u16 kind; u8 unknown_10[8]; f32 time; } Work;
typedef struct Pulse { f32 value, limit, step; } Pulse;
extern Pulse D_00543C70[];
extern f32 D_0042803C;
extern void append_render_queue_record(void *);
static inline void set_color(Work *work, u8 red, u8 green, u8 blue, u8 alpha)
{
    work->node[0x1C] = red;
    work->node[0x1D] = green;
    work->node[0x1E] = blue;
    work->node[0x1F] = alpha;
}
static inline void advance_pulse(Pulse *pulse)
{
    if (pulse->step != 0.0f) {
        pulse->value += D_0042803C * pulse->step;
        if (pulse->step > 0.0f) {
            if (pulse->value > pulse->limit) {
                pulse->value = pulse->limit;
                pulse->step = 0.0f;
            }
        } else if (pulse->value < pulse->limit) {
            pulse->value = pulse->limit;
            pulse->step = 0.0f;
        }
    }
}
static inline void scale_node(u8 *node, s16 index)
{
    if (D_00543C70[index].step) {
        D_00543C70[index].value += D_0042803C * D_00543C70[index].step;
        if (D_00543C70[index].step > 0.0f) {
            if (D_00543C70[index].value > D_00543C70[index].limit) {
                D_00543C70[index].value = D_00543C70[index].limit;
                D_00543C70[index].step = 0.0f;
            }
        } else if (D_00543C70[index].value < D_00543C70[index].limit) {
            D_00543C70[index].value = D_00543C70[index].limit;
            D_00543C70[index].step = 0.0f;
        }
    }
    *(f32 *)(node + 0x50) = *(f32 *)(node + 0x54) = *(f32 *)(node + 0x58) = D_00543C70[index].value;
}
void func_00285AF0(u8 *task)
{
    Work *work = (Work *)(task + 0x30);
    f32 alpha = 0.0f;
    if (*(u16 *)(task + 0x3E) & 2) {
        if (work->time < 16.0f) {
            work->time += D_0042803C;
            if (!(work->time < 16.0f))
                work->time = 16.0f;
            if (work->time < 4.0f)
                alpha = work->time / 4.0f;
            else
                alpha = (16.0f - work->time) / 12.0f;
        }
        set_color(work, 255, 255, 255, 255.0f * alpha);
    } else {
        set_color(work, 0, 0, 0, 0);
    }
    scale_node(work->node, work->kind & 1);
    append_render_queue_record(work->node);
}
