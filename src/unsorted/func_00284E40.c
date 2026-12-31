#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct State {
    u8 *first;
    u8 *second;
    u8 *effect;
    u8 unknown_0C[0x31];
    s8 step;
    u8 unknown_3E[2];
    f32 delay;
} State;
typedef struct Work {
    u8 unknown_00[5];
    s8 type;
    u8 unknown_06[2];
    State *state;
} Work;
typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;
extern f32 D_0042803C;
extern u8 D_0046A5C9[];
extern s8 func_00282AF0(u8 *);
extern void func_002831D0(u8 *);
extern void func_00283B30(State *);
extern u8 *func_0028D530(u8, u8);
extern void func_00284BE0(void *);

void func_00284E40(Task *task)
{
    u8 effect;
    Work *work = &task->work;
    State *state = work->state;

    func_00283B30(state);
    if (!(state->delay <= 0.0f)) {
        state->delay -= D_0042803C;
        return;
    }
    if (func_00282AF0(state->first) != 8)
        return;
    if (func_00282AF0(state->second) != 8)
        return;
    if (state->first != 0) {
        func_002831D0(state->first);
        state->first = 0;
    }
    if (state->second != 0) {
        func_002831D0(state->second);
        state->second = 0;
    }
    switch (work->type) {
    case 0:
        effect = 2;
        break;
    case 1:
        effect = 6;
        break;
    case 2:
        effect = 4;
        break;
    case 3:
        effect = 6;
        break;
    }
    state->effect = func_0028D530(effect, D_0046A5C9[0]);
    state->step = 6;
    set_task_callback(task, func_00284BE0);
}
