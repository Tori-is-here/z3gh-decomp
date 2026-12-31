#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Item {
    s32 kind;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 delay;
    u8 unknown_18[0x18];
} Item;

typedef struct Work {
    u8 unknown_000[0x40];
    f32 red, green, blue;
    f32 alpha;
    s32 selected;
    s32 other;
    u8 unknown_058[0xC8];
    Item items[3];
    u8 unknown_1B0[0x10];
    s32 voice;
} Work;

typedef struct Timer {
    s32 time;
    s32 unknown_04;
    s32 choice;
    s32 state;
} Timer;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Timer timer;
} Task;

extern Work *D_0042838C;
extern f32 D_0042803C;
extern void func_0026F9A0(void);
extern void func_0026FAE0(void);
extern void func_00270070(void);

static inline void set_fade(Task *task, f32 length)
{
    D_0042838C->red = 0.0f;
    D_0042838C->green = 0.0f;
    D_0042838C->blue = 0.0f;
    D_0042838C->alpha = 0.5f - 0.5f * ((length - (f32)task->timer.time * D_0042803C) / length);
}

void func_002708C0(Task *task)
{
    Timer *timer = &task->timer;

    set_fade(task, 60.0f);
    func_0026F9A0();
    func_0026FAE0();
    timer->time++;
    if ((f32)timer->time * D_0042803C >= 60.0f) {
        D_0042838C->alpha = 0.5f;
        timer->time = 0;
        set_task_callback(task, func_00270070);
    }
}
