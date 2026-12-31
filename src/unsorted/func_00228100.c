#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
} Task;

typedef struct Input {
    s8 is_moved, unknown_01, is_accepted, is_cancelled;
    s8 unknown_04[2];
    s8 is_held;
    s8 unknown_07;
} Input;

typedef struct Row {
    s32 unknown_0;
    s32 type;
    s32 unknown_8;
} Row;

typedef struct Panel {
    Task *owner;
    s32 action;
    s16 kind;
    s16 cursor;
    u8 unknown_0C[8];
    s32 top;
    u8 unknown_18[4];
    f32 time;
    f32 held;
    u8 unknown_24[4];
    s32 state;
    f32 state_time;
    f32 x, y;
} Panel;

typedef struct PanelTask {
    Task task;
    u8 unknown_20[0x10];
    Panel panel;
} PanelTask;

typedef struct Runtime {
    u8 unknown_0000[0x1070];
    s16 mode;
    u8 unknown_1072[0x3E];
    s32 flags;
    u8 unknown_10B4[0xE];
    s16 profile;
    s16 result;
    s16 menu;
} Runtime;

extern Row D_00408660[];
extern Runtime *D_00427A04;
extern Row **D_00427A20[2];
extern f32 D_00428304;
extern f32 D_004960D0[];
extern Input D_00541870[];
extern s32 D_00541880[];
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00225410(Task *);
extern s32 func_002263B0(Panel *);
extern void func_002285D0(Task *);
extern void func_00228E60(Panel *);
extern u32 func_00229210(void);
extern void func_00229640(Input *);

extern void func_00228100(PanelTask *);

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == NULL ? NULL : callback;
}

static inline s32 get_answer(Panel *panel)
{
    if (D_00541870[0].is_accepted) {
        if (panel->cursor == 0)
            return 0;
        else
            return 1;
    }
    if (D_00541870[0].is_moved) {
        panel->cursor ^= 1;
        play_sound(2);
    }
    if (D_00541870[0].is_cancelled)
        return 1;
    return -1;
}

static inline Row *get_rows(Runtime *runtime)
{
    return runtime->profile == -1 && !runtime->menu ? D_00408660 : D_00427A20[runtime->menu][runtime->mode];
}

void func_00228100(PanelTask *task)
{
    Runtime *runtime = D_00427A04;
    Panel *panel = &task->panel;
    Row *rows = get_rows(runtime);

    func_00228E60(panel);
    if (runtime->flags & 2) {
        Runtime *current = D_00427A04;

        switch (panel->state) {
        case 0:
            panel->state_time += D_00428304;
            if (!(panel->state_time < 8.0f))
                panel->state = 1;
            break;
        case 1:
            break;
        case 2:
            panel->state_time += D_00428304;
            if (!(panel->state_time < 8.0f))
                current->flags &= ~2;
            break;
        }
        panel->held += D_00428304;
    } else {
        func_00229640(D_00541870);
        func_00229210();
        if (D_00541870[0].is_held)
            panel->held += D_00428304;
        else
            panel->held = 0.0f;
        if (D_00541880[0] == 0)
            return;
    }
    switch (panel->action) {
    case 3:
        panel->time += D_00428304;
        if (!(panel->time < 8.0f)) {
            panel->action = 4;
            panel->time = 0.0f;
            set_callback(&task->task, (void (*)(Task *))func_00228100);
        }
        break;
    case 4:
        switch (rows[panel->kind].type) {
        case 0:
            switch (get_answer(panel)) {
            case -1:
                return;
            case 1:
                panel->action = 5;
                runtime->result = -1;
                panel->time = 0.0f;
                play_sound(5);
                break;
            case 0:
                panel->action = 2;
                panel->time = 0.0f;
                set_callback(&task->task, func_002285D0);
                set_callback(panel->owner, func_00225410);
                play_sound(3);
                break;
            }
            break;
        case 1:
            switch (func_002263B0(panel)) {
            case -3:
                break;
            default:
                panel->action = 5;
                runtime->result = -1;
                panel->time = 0.0f;
                play_sound(5);
                break;
            }
            break;
        }
        break;
    case 5:
        panel->time += D_00428304;
        if (!(panel->time < 8.0f)) {
            panel->action = 1;
            panel->time = 0.0f;
            panel->cursor = 0;
            set_callback(&task->task, func_002285D0);
            set_callback(panel->owner, func_00225410);
        }
        break;
    }
}
