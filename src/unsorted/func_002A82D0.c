#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
} Task;

typedef struct Work {
    u8 unknown_00[0x5C];
    f32 time;
    f32 duration;
} Work;

extern Work *D_00428480;
extern s32 D_004C6F08[];
extern f32 D_004960D0[];
extern f32 func_002B7BA0(void);
extern void func_002A7F30(f32 *);
extern s32 func_002A7A50(s32);
extern void func_002A1060(void);
extern void func_002895F0(s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_002A8200(void);

static inline void fill(f32 *color, f32 value)
{
    s32 i;

    for (i = 0; i < 4; i++)
        color[i] = value;
}

void func_002A82D0(Task *task)
{
    Work *work = D_00428480;
    f32 color[4];

    fill(color, 1.0f);
    color[3] = work->time / work->duration;
    work->time += func_002B7BA0();
    func_002A7F30(color);
    if (!(work->time <= work->duration) || func_002A7A50(3) == 0) {
        func_002A1060();
        func_002895F0(D_004C6F08[0], D_004C6F08[0]);
        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(0, 0, 20, 0);
        work->time = 0.0f;
        work->duration = 120.0f;
        task->callback = checked_callback(func_002A8200);
    }
}
