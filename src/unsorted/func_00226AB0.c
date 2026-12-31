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

typedef struct Cards {
    struct {
        s32 values[16];
    } items;

    u16 unknown_40, unknown_42, unknown_44, unknown_46, unknown_48;

    struct {
        s8 values[6];
    } levels;
} Cards;

typedef struct Decks {
    u8 unknown_00[0xC];
    Cards *entries;
} Decks;

typedef struct Profile {
    u8 unknown_00[0x4E];
    s16 deck;
    u8 unknown_50[0x10];
    Cards cards;
} Profile;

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
    u8 unknown_0000[0x10B0];
    s32 flags;
    u8 unknown_10B4[0xE];
    s16 profile;
    s16 result;
} Runtime;

extern Runtime *D_00427A04;
extern f32 D_00428304;
extern f32 D_004960D0[];
extern Input D_00541870[];
extern s32 D_00541880[];
extern u32 D_00541888[];
extern Decks *D_00541898[];
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern Profile *func_0021EC40(u32);
extern void func_00223170(Task *);
extern s32 func_002263B0(Panel *);
extern void func_00226910(Task *);
extern void func_00227240(Task *);
extern void func_00228E60(Panel *);
extern u32 func_00229210(void);
extern void func_00229640(Input *);
extern s32 func_0031EBF0(Decks *, s32, s32);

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

static inline void copy_cards(Cards *cards, const Cards *source)
{
    cards->items = source->items;
    cards->unknown_40 = source->unknown_40;
    cards->unknown_42 = source->unknown_42;
    cards->unknown_44 = source->unknown_44;
    cards->unknown_46 = source->unknown_46;
    cards->unknown_48 = source->unknown_48;
    cards->levels = source->levels;
}

void func_00226AB0(PanelTask *task)
{
    Runtime *runtime = D_00427A04;
    Panel *panel = &task->panel;
    Profile *profile;
    s32 answer;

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
        return;
    }
    func_00229640(D_00541870);
    D_00541888[0] = func_00229210();
    if (D_00541888[0] != 0)
        return;
    if (D_00541870[0].is_held)
        panel->held += D_00428304;
    else
        panel->held = 0.0f;
    if (D_00541880[0] == 0)
        return;
    switch (panel->kind) {
    case 9:
    case 10:
        switch (get_answer(panel)) {
        case -1:
            return;
        case 1:
            panel->action = 5;
            runtime->result = -1;
            panel->time = 0.0f;
            set_callback(&task->task, func_00226910);
            play_sound(5);
            break;
        case 0:
            panel->action = 2;
            panel->time = 0.0f;
            set_callback(&task->task, func_00227240);
            set_callback(panel->owner, func_00223170);
            play_sound(3);
            break;
        }
        break;
    case 8:
        profile = func_0021EC40(runtime->profile);
        answer = func_002263B0(panel);
        switch (answer) {
        case -3:
            return;
        case -2:
            answer = func_0031EBF0(D_00541898[0], panel->top + panel->cursor, 0);
            runtime->result = 0;
            profile->deck = -1;
            copy_cards(&profile->cards, &D_00541898[0]->entries[answer]);
            panel->action = 2;
            panel->x = 0.0f;
            panel->y = 0.0f;
            panel->time = 0.0f;
            set_callback(&task->task, func_00227240);
            set_callback(panel->owner, func_00223170);
            play_sound(3);
            break;
        case -1:
            runtime->result = -1;
            profile->deck = -2;
            panel->action = 5;
            panel->x = 400.0f;
            panel->y = 340.0f;
            panel->time = 0.0f;
            set_callback(&task->task, func_00226910);
            play_sound(5);
            break;
        default:
            runtime->result = 0;
            profile->deck = answer;
            panel->action = 2;
            panel->x = 0.0f;
            panel->y = 0.0f;
            panel->time = 0.0f;
            set_callback(&task->task, func_00227240);
            set_callback(panel->owner, func_00223170);
            play_sound(3);
            break;
        }
        break;
    }
}
