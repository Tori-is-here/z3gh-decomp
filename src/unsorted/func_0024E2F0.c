#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Task Task;

typedef struct Body {
    u8 unknown_00[0x2C];
    s32 radius;
} Body;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
} Actor;

typedef struct Source {
    u8 unknown_00[6];
    s16 time;
    Actor *actor;
    Body *body;
    u8 unknown_10[0x20];
    f32 position[4];
} Source;

typedef struct Work {
    u8 unknown_00[4];
    s16 flags;
    s16 time;
    Actor *actor;
    Body *body;
    Source *source;
    s32 level;
    s32 index;
    s32 unknown_1C;
    f32 offset[4];
    f32 position[4];
} Work;

struct Task {
    u8 unknown_00[0x30];
    Work work;
};

typedef struct State {
    u8 unknown_00[0x34];
    Task *tasks[2][4];
    s32 active[2][4];
} State;

extern State *D_00427A64;
extern char D_00422410[];
extern Task *register_tcb(void (*)(Task *), s32, s32, s32, s32, char *);
extern void func_0024E120(Task *);
extern void *memset(void *, s32, u32);
extern void func_0020F730(void *, Actor *, s32);

void func_0024E2F0(Source *source, s32 index)
{
    s32 side = source->actor->side;
    Work *work;
    Task *task;

    D_00427A64->tasks[side][index] = register_tcb(func_0024E120, 0, 0x3710, 0x400, 0x800002, D_00422410);
    {
        Task *(*tasks)[4] = D_00427A64->tasks;

        task = tasks[side][index];
    }
    D_00427A64->active[side][index] = 1;
    work = &task->work;
    memset(work, 0, 0x40);
    work->body = source->body;
    work->actor = source->actor;
    work->index = index;
    work->source = source;
    func_0020F730(work->offset, source->actor, source->body->radius);
    vu_copy(work->position, source->position);
    work->flags |= 0x1C00;
    switch (index) {
    case 0:
        work->level = 1;
        work->time = source->time * 0.1f;
        work->flags |= 0x200;
        break;
    case 1:
        work->level = 1;
        work->time = source->time * 0.1f;
        work->flags |= 0x200;
        break;
    case 2:
        work->level = 2;
        work->time = source->time;
        break;
    case 3:
        work->level = 3;
        work->time = source->time * 0.1f;
        work->flags |= 0x200;
        break;
    }
}
