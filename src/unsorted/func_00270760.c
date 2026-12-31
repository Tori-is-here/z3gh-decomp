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
extern f32 D_004960D4[];
extern s32 D_0040BD80[];
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void func_0026FAE0(void);
extern void func_00273F90(void);
extern void func_002700B0(void);

static inline void play_voice(s32 line)
{
    cleanup_audio_routes(1);
    set_audio_route_gain(1, D_004960D4[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, line | 0x20000, 0);
}

static inline void set_fade(Task *task, f32 length)
{
    D_0042838C->red = 0.0f;
    D_0042838C->green = 0.0f;
    D_0042838C->blue = 0.0f;
    D_0042838C->alpha = 0.5f * ((length - (f32)task->timer.time * D_0042803C) / length);
}

void func_00270760(Task *task)
{
    Timer *timer = &task->timer;
    Item *item;

    set_fade(task, 60.0f);
    func_0026FAE0();
    timer->time++;
    if ((f32)timer->time * D_0042803C < 60.0f)
        return;
    D_0042838C->items[1].unknown_0C = 0;
    D_0042838C->voice = 4;
    item = &D_0042838C->items[2];
    item->unknown_10 = -1;
    item->unknown_08 = 0;
    play_voice(D_0040BD80[0]);
    D_0042838C->alpha = 0.0f;
    timer->time = 0;
    timer->choice = D_0042838C->selected;
    timer->state = 4;
    func_00273F90();
    task->callback = checked_callback(func_002700B0);
}
