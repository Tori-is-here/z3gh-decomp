#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
} Task;

typedef struct Input {
    s8 move, turn, is_accepted, is_cancelled;
    s8 is_closed, unknown_05;
    s8 is_held;
    s8 unknown_07[9];
    s32 is_open;
    u8 unknown_14[0x10];
    s32 is_searching;
    u8 unknown_28[4];
    s32 selected, count;
} Input;

typedef struct Header {
    s32 count;
    s32 mode;
    f32 x, y;
} Header;

typedef struct Row {
    s32 result;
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

typedef struct Profile {
    u8 unknown_00[0x1C];
    s32 selected;
} Profile;

typedef struct Runtime {
    u8 unknown_0000[0x1070];
    s16 mode;
    u8 unknown_1072[0x3E];
    s32 flags;
    u8 unknown_10B4[0xC];
    s16 player;
    s16 profile;
    s16 result;
    s16 menu;
    u8 unknown_10C8[0xB4];
    s32 unknown_117C;
} Runtime;

extern Header D_00408570[];
extern Row D_00408660[];
extern Runtime *D_00427A04;
extern Header *D_00427A18[2];
extern Row **D_00427A20[2];
extern f32 D_00428304;
extern f32 D_004960D0[];
extern Input D_00541870;
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_0021E940(s32);
extern Profile *func_0021EC40(s32);
extern void func_00224F90(Task *);
extern void func_00228100(Task *);
extern void func_00228E60(Panel *);
extern u32 func_00229210(void);
extern void func_00229640(Input *);
extern void func_00229820(void);
extern void retire_tcb_record(void *);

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

static inline Row *get_rows(Runtime *runtime)
{
    return runtime->profile == -1 && !runtime->menu ? D_00408660 : D_00427A20[runtime->menu][runtime->mode];
}

static inline Header *get_header(Runtime *runtime)
{
    return runtime->profile == -1 && !runtime->menu ? D_00408570 : &D_00427A18[runtime->menu][runtime->mode];
}

static inline s32 get_player(Runtime *runtime)
{
    return runtime->profile == -1 ? func_0021E940(runtime->player) : runtime->profile;
}

static inline Profile *get_profile(s32 player)
{
    if (player == -1)
        return NULL;
    return func_0021EC40(player);
}

void func_002285D0(PanelTask *task)
{
    Runtime *runtime = D_00427A04;
    Panel *panel = &task->panel;
    Header *header = get_header(runtime);
    Row *rows = get_rows(runtime);
    Profile *profile = get_profile(get_player(runtime));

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
        func_00229640(&D_00541870);
        func_00229210();
        if (D_00541870.is_held)
            panel->held += D_00428304;
        else
            panel->held = 0.0f;
        if (D_00541870.is_open == 0)
            return;
    }
    switch (panel->action) {
    case 0:
        panel->time += D_00428304;
        if (!(panel->time < 8.0f)) {
            panel->action = 1;
            panel->time = 0.0f;
        }
        break;
    case 1:
        if (D_00541870.is_accepted) {
            switch (rows[panel->kind].type) {
            case -1:
                panel->action = 2;
                runtime->result = rows[panel->kind].result;
                panel->time = 0.0f;
                play_sound(22);
                return;
            case 1:
                if (runtime->profile == -1) {
                    play_sound(6);
                } else {
                    panel->action = 3;
                    panel->time = 0.0f;
                    panel->cursor = 0;
                    panel->x = header->x;
                    panel->y = header->y;
                    if (D_00541870.is_searching == 0) {
                        panel->top = profile->selected;
                    } else {
                        s32 selected = D_00541870.selected;
                        s32 last = D_00541870.count - 7;

                        panel->top = selected;
                        if (selected > last) {
                            panel->top = last;
                            panel->cursor = selected - last;
                        }
                    }
                    set_callback(&task->task, func_00228100);
                    set_callback(panel->owner, func_00224F90);
                    play_sound(21);
                }
                return;
            case 0:
                panel->action = 3;
                runtime->result = rows[panel->kind].result;
                panel->cursor = 1;
                set_callback(&task->task, func_00228100);
                set_callback(panel->owner, func_00224F90);
                play_sound(21);
                return;
            }
        }
        if (D_00541870.move) {
            panel->kind -= D_00541870.move;
            if (panel->kind < 0)
                panel->kind = header->count - 1;
            if (panel->kind >= header->count)
                panel->kind = 0;
            play_sound(2);
        }
        if (D_00541870.is_cancelled || D_00541870.is_closed) {
            if (runtime->menu == 0) {
                panel->action = 2;
                runtime->result = 0;
                panel->time = 0.0f;
                play_sound(5);
            }
        }
        break;
    case 2:
        panel->time += D_00428304;
        if (!(panel->time < 8.0f)) {
            retire_tcb_record(panel->owner);
            retire_tcb_record(task);
            runtime->unknown_117C = 0;
            func_00229820();
        }
        break;
    }
}
