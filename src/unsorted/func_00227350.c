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
    s16 opponent, level, time_limit, is_unlimited, is_fixed, stage;
} Runtime;

typedef struct Pad {
    u8 unknown_00[0xB8];
} Pad;

typedef struct Player {
    s16 pad_index;
    u8 unknown_0002[0xB56];
    Pad pad;
    u8 unknown_0C10[0x1420];
} Player;

typedef struct Render {
    u8 unknown_0000[0x1BD4];
    Player players[3];
    u8 unknown_7C64[0xD53];
    s8 opponent, level, time_limit, is_unlimited, is_fixed;
} Render;

extern Runtime *D_00427A04;
extern f32 D_00428304;
extern Render *g_render_data_base;
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern Input D_00541870;
extern Pad g_pads[];
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_0021E940(s32);
extern Profile *func_0021EC40(s32);
extern void func_00222DB0(Task *);
extern void func_00227240(Task *);
extern void func_002270B0(Task *);
extern void func_00228E60(Panel *);
extern u32 func_00229210(void);
extern void func_00229640(Input *);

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

static inline s32 get_player(Runtime *runtime)
{
    return runtime->profile == -1 ? func_0021E940(runtime->player) : runtime->profile;
}

static inline Profile *get_profile(s32 player)
{
    return player == -1 ? NULL : func_0021EC40(player);
}

static inline void set_opponent(s32 opponent)
{
    Render *render = g_render_data_base;
    s32 player;
    s32 pad;

    render->opponent = opponent;
    player = render->players[0].pad_index == D_0046A5D6[0];
    pad = opponent == 4 ? 1 - D_0046A5D6[0] : -1;
    if (pad > -1)
        memcpy(&render->players[player].pad, &g_pads[pad], sizeof(Pad));
    render->players[player].pad_index = pad;
}

void func_00227350(PanelTask *task)
{
    Panel *panel = &task->panel;
    Runtime *runtime = D_00427A04;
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
        return;
    }
    func_00229640(&D_00541870);
    func_00229210();
    if (D_00541870.is_held)
        panel->held += D_00428304;
    else
        panel->held = 0.0f;
    if (D_00541870.is_open == 0)
        return;
    if (D_00541870.is_accepted) {
        switch (panel->kind) {
        case 0:
            panel->action = 2;
            runtime->result = 0;
            panel->time = 0.0f;
            set_callback(&task->task, func_00227240);
            play_sound(5);
            return;
        case 7:
            panel->action = 2;
            runtime->result = 1;
            panel->time = 0.0f;
            set_callback(&task->task, func_00227240);
            play_sound(22);
            return;
        case 8:
            if (profile != NULL) {
                if (runtime->profile == -1) {
                    play_sound(6);
                } else {
                    panel->action = 3;
                    panel->time = 0.0f;
                    panel->x = 400.0f;
                    panel->y = 340.0f;
                    panel->cursor = 0;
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
                    set_callback(&task->task, func_002270B0);
                    set_callback(panel->owner, func_00222DB0);
                    play_sound(21);
                }
                return;
            }
            break;
        case 9:
            panel->action = 3;
            runtime->result = 2;
            panel->cursor = 1;
            set_callback(&task->task, func_002270B0);
            set_callback(panel->owner, func_00222DB0);
            play_sound(21);
            return;
        case 10:
            panel->action = 3;
            runtime->result = 3;
            panel->cursor = 1;
            set_callback(&task->task, func_002270B0);
            set_callback(panel->owner, func_00222DB0);
            play_sound(21);
            return;
        }
    }
    if (D_00541870.move) {
        s32 is_skipped;

        panel->kind -= D_00541870.move;
        do {
            is_skipped = 0;
            if (panel->kind == 2 && runtime->opponent != 3) {
                panel->kind -= D_00541870.move;
                is_skipped = 1;
            }
            if (panel->kind > 2 && panel->kind < 6 && (runtime->opponent == 3 || runtime->opponent == 4)) {
                panel->kind -= D_00541870.move;
                is_skipped = 1;
            }
            if (panel->kind < 0) {
                panel->kind = 10;
                is_skipped = 1;
            }
            if (panel->kind >= 11) {
                panel->kind = 0;
                is_skipped = 1;
            }
        } while (is_skipped);
        play_sound(2);
    }
    if (D_00541870.turn) {
        switch (panel->kind) {
        case 1:
            runtime->opponent += D_00541870.turn;
            if (runtime->opponent < 0)
                runtime->opponent = 4;
            if (runtime->opponent >= 5)
                runtime->opponent = 0;
            set_opponent(runtime->opponent);
            play_sound(2);
            break;
        case 2:
            runtime->level += D_00541870.turn;
            if (runtime->level < 0)
                runtime->level = 4;
            if (runtime->level >= 5)
                runtime->level = 0;
            g_render_data_base->level = runtime->level;
            play_sound(2);
            break;
        case 3:
            runtime->time_limit += D_00541870.turn;
            if (runtime->time_limit < 0)
                runtime->time_limit = 2;
            if (runtime->time_limit >= 3)
                runtime->time_limit = 0;
            g_render_data_base->time_limit = runtime->time_limit;
            play_sound(2);
            break;
        case 4:
            runtime->is_unlimited ^= 1;
            g_render_data_base->is_unlimited = runtime->is_unlimited;
            play_sound(2);
            break;
        case 5:
            runtime->is_fixed ^= 1;
            g_render_data_base->is_fixed = runtime->is_fixed;
            play_sound(2);
            break;
        case 6:
            runtime->stage += D_00541870.turn;
            if (runtime->stage < 0)
                runtime->stage = 3;
            if (runtime->stage >= 4)
                runtime->stage = 0;
            play_sound(2);
            break;
        }
    }
    if (D_00541870.is_cancelled || D_00541870.is_closed) {
        panel->action = 2;
        runtime->result = 0;
        panel->time = 0.0f;
        set_callback(&task->task, func_00227240);
        play_sound(5);
    }
}
