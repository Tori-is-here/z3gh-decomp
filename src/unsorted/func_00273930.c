#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Track {
    s32 index;
    s32 unknown_04;
    s32 tick;
    s32 hidden;
    u8 unknown_10[0x20];
} Track;

typedef struct Cursor {
    s32 selection, left, right;
} Cursor;

typedef struct Menu {
    u8 unknown_00[0x30];
    Cursor cursor;
    s32 unknown_3C;
    Track tracks[7];
} Menu;

typedef struct Task {
    u8 unknown_00[0x1C];
    void *callback;
    u8 unknown_20[0x10];
    s32 countdown;
} Task;

extern Menu *D_00428398;
extern u16 D_0058664E[], D_00586706[], D_00586652[], D_005866B2[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern void func_00273770(void);
extern void func_00273480(void);
extern void func_00273860(void *);
extern void func_00273D20(void *);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_002BD7D0(u64, u8);

static inline void play_sound(s32 id)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, id, 0);
}

static inline void start_track(s32 track, s32 index)
{
    Track *item = &D_00428398->tracks[track];
    item->index = index;
    item->tick = 0;
}

static inline void set_hidden(s32 hidden)
{
    Track *track = &D_00428398->tracks[2];
    track->hidden = hidden;
    track->tick = 0;
}

static inline void slide(s32 index)
{
    Track *track = &D_00428398->tracks[2];
    track->hidden = 0;
    track->index = index;
    track->tick = 0;
}

void func_00273930(Task *task)
{
    s32 *countdown = &task->countdown;
    Cursor *cursor;
    s32 selection;
    s32 held;
    s32 pressed;

    func_00273770();
    func_00273480();
    pressed = (D_00586652[0] | D_005866B2[0]) | (D_0058670A[0] | D_0058676A[0]);
    held = D_0058664E[0] | D_00586706[0];
    if ((held & 0x1000) || (held & 0x4000)) {
        play_sound(5);
        start_track(0, 1);
        start_track(1, 4);
        set_hidden(1);
        if (D_00428398->cursor.selection != 0)
            start_track(3, 9);
        if (D_00428398->cursor.selection != 13)
            start_track(4, 12);
        start_track(5, 15);
        start_track(6, 19);
        *countdown = 60;
        set_task_callback(task, func_00273D20);
        return;
    }
    if (held & 1) {
        func_002BD7D0(0x10000000040000, 3);
        pressed = 0;
    }
    cursor = &D_00428398->cursor;
    selection = cursor->selection;
    switch (pressed & 0x50) {
    case 0x10:
        if (--cursor->selection < 0) {
            D_00428398->cursor.selection = 0;
            break;
        }
        D_00428398->cursor.left = D_00428398->cursor.selection;
        D_00428398->cursor.right = D_00428398->cursor.selection + 1;
        slide(3);
        if (D_00428398->cursor.selection == 0)
            start_track(3, 9);
        if (selection == 13)
            start_track(4, 11);
        start_track(5, 14);
        start_track(6, 18);
        play_sound(2);
        set_task_callback(task, func_00273860);
        break;
    case 0x40:
        if (++cursor->selection > 13) {
            D_00428398->cursor.selection = 13;
            break;
        }
        D_00428398->cursor.left = D_00428398->cursor.selection - 1;
        D_00428398->cursor.right = D_00428398->cursor.selection;
        slide(5);
        if (selection == 0)
            start_track(3, 8);
        if (D_00428398->cursor.selection == 13)
            start_track(4, 12);
        start_track(5, 14);
        start_track(6, 18);
        play_sound(2);
        set_task_callback(task, func_00273860);
        break;
    }
}
