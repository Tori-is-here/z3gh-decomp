#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x50];
    f32 scale[3];
    f32 alpha;
} Node;
typedef struct Work {
    u8 unknown_00[8];
    Node *node;
    u8 unknown_0C[2];
    u16 kind;
    u8 unknown_10[4];
    f32 time;
} Work;
typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
    u8 unknown_20[0x10];
    Work work;
} Task;
typedef struct Pulse {
    f32 value;
    f32 limit;
    f32 step;
} Pulse;
extern Pulse D_00543C70[];
extern f32 D_0042803C;
extern void append_render_queue_record(void *);
extern void func_00285AF0(Task *);

static inline void scale_node(Node *node, s16 index)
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
    node->scale[0] = node->scale[1] = node->scale[2] = D_00543C70[index].value;
}

void func_00285D30(Task *task)
{
    Node *node = task->work.node;
    f32 alpha;
    Work *work = &task->work;

    work->time += D_0042803C;
    if (work->time > 14.0f)
        work->time = 14.0f;
    alpha = work->time;
    alpha /= 14.0f;
    node->alpha = alpha;
    scale_node(work->node, work->kind & 1);
    append_render_queue_record(work->node);
    if (work->time < 14.0f)
        return;
    task->callback = func_00285AF0 == 0 ? 0 : func_00285AF0;
}
