/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_21D260.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    void *callback;
} Task;

typedef struct Panel {
    Task *task;
    s32 state;
    s16 unknown_08;
    s16 scroll;
    u8 unknown_0C[8];
    s32 selected;
    u8 unknown_18[4];
    f32 time;
    f32 wait;
    u8 unknown_24[4];
    s32 fade_state;
    f32 fade_time;
    s32 unknown_30;
    s32 unknown_34;
} Panel;

typedef struct Owner {
    u8 unknown_00[0x1C];
    void *callback;
    u8 unknown_20[0x10];
    Panel panel;
} Owner;

typedef struct Work {
    u8 unknown_0000[0x10B0];
    s32 flags;
    u8 unknown_10B4[0xC];
    s16 pad;
    s16 player;
} Work;

typedef struct Player {
    u8 unknown_00[0x1C];
    s32 character;
    u8 unknown_20[0x2E];
    s16 state;
} Player;

extern Work *D_00427A04;
extern f32 D_00428304;

typedef struct Input {
    u8 unknown_00[6];
    s8 is_held;
    u8 unknown_07[9];
    s32 is_open;
    u8 unknown_14[0x10];
    s32 is_searching;
    u8 unknown_28[4];
    s32 selected;
    s32 count;
} Input;

extern Input D_00541870;
extern s32 func_0021E940(s16);
extern Player *func_0021EC40(s32);
extern void func_00228E60(Panel *);
extern u32 func_00229210(void);
extern void func_00229640(void *);
extern void func_00222DB0(void *);
extern void func_002270B0(void *);
extern void func_00227350(void *);

static inline Player *get_player(Work *work)
{
    s32 number = work->player == -1 ? func_0021E940(work->pad) : work->player;

    if (number == -1)
        return NULL;
    return func_0021EC40(number);
}

static inline s32 advance(f32 *time)
{
    *time += D_00428304;
    return !(*time < 8.0f);
}

static inline void update_fade(Panel *panel)
{
    Work *work = D_00427A04;

    switch (panel->fade_state) {
    case 0:
        panel->fade_time += D_00428304;
        if (!(panel->fade_time < 8.0f))
            panel->fade_state = 1;
        break;
    case 1:
        break;
    case 2:
        panel->fade_time += D_00428304;
        if (!(panel->fade_time < 8.0f))
            work->flags &= ~2;
        break;
    }
}

/* Waits for a character search to end, then opens the list at the character that was found. */
void func_00227E90(Owner *owner)
{
    Work *work = D_00427A04;
    Panel *panel = &owner->panel;
    Player *player = get_player(work);

    func_00228E60(panel);
    if (work->flags & 2) {
        update_fade(panel);
        panel->wait += D_00428304;
    } else {
        func_00229640(&D_00541870);
        func_00229210();
        if (D_00541870.is_open == 0) {
            if (D_00541870.is_held != 0)
                panel->wait += D_00428304;
            else
                panel->wait = 0.0f;
            return;
        }
    }
    if (player != NULL && player->state != -2) {
        panel->unknown_08 = 8;
        panel->state = 3;
        panel->scroll = 0;
        if (D_00541870.is_searching == 0) {
            panel->selected = player->character;
        } else {
            s32 selected = D_00541870.selected;
            s32 last = D_00541870.count - 7;

            panel->selected = selected;
            if (last < selected) {
                panel->selected = last;
                panel->scroll = selected - last;
            }
        }
        panel->unknown_30 = 0;
        panel->unknown_34 = 0;
        set_task_callback(owner, func_002270B0);
        set_task_callback(panel->task, func_00222DB0);
    }
    panel->time += D_00428304;
    if (!(panel->time < 8.0f)) {
        panel->state = 1;
        panel->time = 0.0f;
        set_task_callback(owner, func_00227350);
    }
}
