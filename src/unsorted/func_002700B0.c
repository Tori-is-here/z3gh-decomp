#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task Task;

typedef struct Item {
    s32 id;
    s32 unknown_04;
    s32 time;
    s32 delay;
    s32 unknown_10;
    s32 length;
    u8 unknown_18[0x18];
} Item;

typedef struct Group {
    s32 id;
    s32 unknown_04;
    s32 time;
    s32 unknown_0C;
    s32 values[8];
} Group;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Work {
    u8 unknown_000[0x18];
    Task *task;
    u8 unknown_01C[8];
    Resource *resource;
    u8 unknown_028[0x28];
    s32 level;
    s32 mode;
    u8 unknown_058[0x38];
    Item items[8];
    Group group;
    Item last;
} Work;

typedef struct State {
    s32 step;
    s32 unknown_04;
    s32 mode;
    s32 next;
} State;

struct Task {
    u8 unknown_00[0x30];
    State state;
};

extern Work *D_0042838C;
extern f32 D_004960D4[];
extern s32 D_0040BD74[];
extern void func_0026F9A0(void);
extern void func_0026FAE0(void);
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern u8 D_004283E0[8];
extern void func_00119B48(void *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_001F3620(s32, s32);
extern void func_00273F20(void);
extern void func_00274030(void);
extern void func_00294360(void);
extern void func_002BD7D0(u64, u8);
extern void func_0026E750(), func_0026EC20(), func_002708C0(), func_00270F80();

static inline void start(s32 animation, s32 index)
{
    Item *item;
    s32 line;

    D_0042838C->items[6].unknown_10 = animation;
    item = &D_0042838C->items[5];
    item->unknown_10 = -1;
    item->time = 0;
    line = D_0040BD74[index];
    cleanup_audio_routes(1);
    set_audio_route_gain(1, D_004960D4[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, line | 0x20000, 0);
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void restart(s32 index, s32 id)
{
    Item *item = &D_0042838C->items[index];

    item->id = id;
    item->time = 0;
}

static inline void stop_line(void)
{
    Item *item;

    D_0042838C->items[6].unknown_10 = -1;
    item = &D_0042838C->items[5];
    item->unknown_10 = -1;
    item->time = 0;
}

static inline void show_level(s32 level)
{
    switch (level) {
    case 0:
        start(1, 0);
        break;
    case 1:
        start(2, 1);
        break;
    case 2:
        start(3, 2);
        break;
    case 3:
        start(4, 3);
        break;
    }
}

void func_002700B0(Task *task)
{
    State *state = &task->state;
    s32 pressed;
    s32 repeated;
    s32 level;
    Item *item;

    func_0026F9A0();
    func_0026FAE0();
    repeated = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    pressed = D_0058664E[0] | D_00586706[0];
    level = D_0042838C->level;
    if (pressed & 0x1000) {
        play_sound(5);
        func_00294360();
        set_audio_route_state(1, 1);
        func_001F3620(5, 0);
        restart(0, 3);
        restart(1, 9);
        restart(2, 0x30);
        item = &D_0042838C->items[3];
        item->id = 0xE;
        item->time = 0;
        item->length = 0;
        item = &D_0042838C->items[4];
        item->delay = 1;
        item->time = 0;
        restart(6, 0xF);
        stop_line();
        restart(7, 0x12);
        set_task_callback(task, func_00270F80);
        return;
    }
    if (pressed & 0x4000) {
        func_00119B48(&D_004283E0);
        switch (level) {
        case 0:
        case 1:
            set_task_callback(task, func_0026EC20);
            return;
        case 2:
            set_task_callback(task, func_0026E750);
            return;
        case 3:
            set_audio_route_state(1, 1);
            play_sound(3);
            item = &D_0042838C->items[4];
            item->delay = 1;
            item->time = 0;
            stop_line();
            D_0042838C->level = level;
            state->step = 0;
            func_00274030();
            func_00273F20();
            set_task_callback(task, func_002708C0);
            return;
        }
    }
    if (pressed & 1) {
        func_002BD7D0(0x0080004100000000, 3);
        return;
    }
    switch (repeated & 0xF0) {
    case 0x10:
        if (level / 2 == 1) {
            level -= 2;
            play_sound(2);
        }
        break;
    case 0x40:
        if (level / 2 == 0) {
            level += 2;
            play_sound(2);
        }
        break;
    case 0x80:
        if (level % 2 == 1) {
            level--;
            play_sound(2);
        }
        break;
    case 0x20:
        if (level % 2 == 0) {
            level++;
            play_sound(2);
        }
        break;
    }
    if (D_0042838C->level != level) {
        D_0042838C->level = level;
        show_level(level);
    }
}
