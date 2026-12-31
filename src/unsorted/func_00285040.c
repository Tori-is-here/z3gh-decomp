#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Scene {
    void *slots[2];
    u8 unknown_08[0x35];
    s8 mode;
    u8 unknown_3E[2];
    f32 timer;
    f32 music_time;
} Scene;

typedef struct State {
    u8 unknown_00[5];
    s8 kind;
    u8 unknown_06[2];
    Scene *scene;
} State;

typedef struct Task {
    u8 unknown_00[0x30];
    State state;
} Task;

typedef struct Player {
    u8 unknown_00[0x90];
    u64 items;
    u8 unknown_98[0xC];
    u16 capsules;
    u8 unknown_A6[0xD61A];
} Player;

typedef struct Save {
    u8 unknown_00[8];
    u64 items;
    s32 capsules;
} Save;

extern s32 D_004283D8[2];
extern Player D_00543C90[2];
extern Save D_0046A5B0;
extern f32 D_0042803C;
extern f32 D_004960D0[];
extern void func_00283B30(Scene *);
extern void func_00282270(void *, u64);
extern s8 func_00282AF0(void *);
extern s8 func_00282AE0(void *);
extern void func_00284760(Task *);
extern void func_00284530(Task *);
extern void func_00284300(Task *);
extern void func_002840C0(Task *);
extern void func_00284FB0(Task *);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);

static inline void collect_items(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((D_004283D8[i] & 0x7FFF) == 4) {
            D_0046A5B0.items |= D_00543C90[i].items;
            D_0046A5B0.capsules |= D_00543C90[i].capsules;
        }
    }
}

static inline void update_music(Scene *scene)
{
    if (scene->music_time < 40.0f) {
        scene->music_time += D_0042803C;
        if (scene->music_time >= 40.0f) {
            func_00145200(1, 0, D_004960D0[0]);
            if (D_004960D0[0] > 0.0f)
                func_00145040(1, 0, 10, 0);
        }
    }
}

void func_00285040(Task *task)
{
    State *state = &task->state;
    Scene *scene = state->scene;
    s32 i;
    s32 j;
    s32 k;

    func_00283B30(scene);
    collect_items();
    for (i = 0; i < 2; i++)
        func_00282270(scene->slots[i], D_0046A5B0.items);
    update_music(scene);
    for (j = 0; j < 2; j++) {
        if (func_00282AF0(scene->slots[j]) <= 3)
            return;
    }
    switch (state->kind) {
    case 0:
        func_00284760(task);
        break;
    case 1:
        func_00284530(task);
        break;
    case 2:
        func_00284300(task);
        break;
    case 3:
        func_002840C0(task);
        break;
    }
    for (k = 0; k < 2; k++) {
        if (func_00282AE0(scene->slots[k]) != 1)
            return;
        if (func_00282AF0(scene->slots[k]) < 5)
            return;
    }
    scene->timer = 30.0f;
    scene->mode = 3;
    set_task_callback(task, func_00284FB0);
}
