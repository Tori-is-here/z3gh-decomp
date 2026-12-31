#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Work {
    u8 unknown_000[0xC];
    void *message;
    u8 unknown_010[0xD4];
    u16 flags;
    u8 unknown_0E6[0x3A];
    f32 timer;
} Work;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Work *work;
} Task;

extern f32 D_0042803C;
extern s16 D_0057E7F4[], D_0057E7C4[], D_0040C390[][2];
extern s32 D_0057E7D0[];
extern s8 D_0046A5CE[];
extern void func_002EE750(Work *);
extern void func_00294360(void);
extern void func_002F04F0(Task *);
extern void func_001F3620(s32, s32);
extern void begin_fade_increment_and_set_ready(s32, void *);
extern void *func_002FF8B0(s16);
extern void func_002EF3E0(void);

static inline s16 get_character(s16 number)
{
    s16 characters[15] = {2, 4, 6, 3, 7, 8, 9, 10, 1, 4, 11, 7, 2, 5, 9};

    return characters[number];
}

void func_002EF480(Task *task)
{
    Work *work = task->work;

    func_002EE750(work);
    work->timer -= D_0042803C;
    if (work->timer > 0.0f)
        return;
    if (D_0057E7F4[0] < 1000) {
        D_0057E7D0[0] = -1;
        if (task->work->flags & 0x80)
            func_00294360();
        func_002F04F0(task);
        func_001F3620(25, 0);
        begin_fade_increment_and_set_ready(10, 0);
    } else {
        Work *next = task->work;
        s16 number = D_0040C390[get_character(D_0057E7F4[0] - 1000)][0];

        D_0057E7C4[0] = number;
        D_0046A5CE[0] = number;
        next->message = func_002FF8B0(7);
        task->callback = checked_callback(func_002EF3E0);
    }
}
