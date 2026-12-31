#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Animation {
    s32 kind;
    s32 unknown_04;
    s32 frame;
    u8 unknown_0C[0x24];
} Animation;

typedef struct Entry {
    s32 id;
    u8 unknown_04[3];
    u8 problems;
} Entry;

typedef struct Scroll {
    s32 frame;
    s32 direction;
} Scroll;

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*step)();
    u8 unknown_20[0x10];
    Scroll work;
} Task;

typedef struct Scene {
    u8 unknown_000[0x18];
    Task *list_task;
    Task *text_task;
    u8 unknown_020[0x20];
    s32 mode;
    s32 unknown_044;
    s32 cursor;
    s32 first;
    u8 unknown_050[8];
    s32 count;
    u8 unknown_05C[8];
    s32 *chosen;
    s32 *chosen_count;
    s32 unknown_06C;
    s32 is_replacing;
    s32 fade;
    s32 unknown_078;
    s32 fade_frame;
    u8 unknown_080[0x24];
    Animation arrows[3];
    s16 ids[0x314];
    Entry entries[11];
} Scene;

extern Scene *D_0042839C;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00289150(s32);
extern void func_00289280(s32, s32, s32, s32);
extern s32 func_00274200(void);
extern s32 func_00274120(void);
extern void func_00275D60();
extern void func_00275360();
extern void func_002766C0();
extern void func_00275CC0();
extern void func_00275D10();
extern void func_002BD7D0(u64, u8);
extern void set_scene_runtime_mode_selection(s32);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void start_task(Task *task, void (*step)(), s32 direction)
{
    set_task_callback(task, step);
    task->work.frame = 0;
    task->work.direction = direction;
}

static inline void scroll_list(s32 direction)
{
    start_task(D_0042839C->list_task, func_00275D60, direction);
    start_task(D_0042839C->text_task, func_00275360, direction);
}

static inline s32 move_up(void)
{
    s32 moved = 1;
    if (--D_0042839C->cursor < 0) {
        D_0042839C->cursor = 0;
        if (D_0042839C->first - 1 < 0)
            moved = 0;
        else
            scroll_list(-1);
    }
    return moved;
}

static inline s32 move_down(void)
{
    s32 moved = 1;
    if (++D_0042839C->cursor >= 9) {
        D_0042839C->cursor = 8;
        if (D_0042839C->first + 1 > D_0042839C->count - 9)
            moved = 0;
        else
            scroll_list(1);
    }
    return moved;
}

static inline s32 page_down(void)
{
    if (D_0042839C->first + 9 < D_0042839C->count) {
        if (!(D_0042839C->count <= D_0042839C->first + 18)) {
            D_0042839C->first += 9;
        } else {
            D_0042839C->first = D_0042839C->count - 9;
            D_0042839C->cursor = 8;
        }
        return 1;
    }
    if (D_0042839C->cursor >= 8)
        return 0;
    D_0042839C->cursor = 8;
    return 1;
}

static inline s32 page_up(void)
{
    if (D_0042839C->first - 9 >= 0) {
        D_0042839C->first -= 9;
        return 1;
    }
    if ((D_0042839C->cursor | D_0042839C->first) == 0)
        return 0;
    D_0042839C->cursor = 0;
    D_0042839C->first = 0;
    return 1;
}

static inline void change_arrow(Animation *arrow, s32 from, s32 to)
{
    if (arrow->kind == from) {
        arrow->kind = to;
        arrow->frame = 0;
    }
}

static inline void show_arrows(void)
{
    Animation *arrow = &D_0042839C->arrows[0];
    if (D_0042839C->first == 0)
        change_arrow(arrow, 2, 3);
    else
        change_arrow(arrow, 3, 2);
    arrow = &D_0042839C->arrows[1];
    if (D_0042839C->first + 9 < D_0042839C->count)
        change_arrow(arrow, 5, 4);
    else
        change_arrow(arrow, 4, 5);
}

static inline s32 selected_id(void)
{
    s32 index = D_0042839C->first + D_0042839C->cursor;
    if (index < 0)
        return -1;
    if (index >= D_0042839C->count)
        return -1;
    return D_0042839C->ids[index];
}

static inline void leave(Task *task)
{
    Scene *scene = D_0042839C;
    scene->fade = 1;
    scene->fade_frame = 0;
    set_task_callback(task, func_002766C0);
}

static inline void refuse(Task *task, s32 message)
{
    set_scene_runtime_mode_selection(message);
    set_task_callback(task, func_00275CC0);
}

/* Handles the list menu of the saved skills: scrolls it, chooses an entry or leaves it. */
void func_00275DE0(Task *task)
{
    Scroll *work = &task->work;
    u32 repeated = (D_00586652[0] | D_005866B2[0]) | (D_0058670A[0] | D_0058676A[0]);
    u32 pressed = D_0058664E[0] | D_00586706[0];
    if (pressed & 0x1000) {
        play_sound(5);
        work->frame = 60;
        leave(task);
        return;
    }
    if ((pressed & 0x4000) && D_0042839C->mode == 1) {
        Entry *entry = &D_0042839C->entries[D_0042839C->cursor + 1];
        s32 problems = entry->problems;
        if (problems == 0) {
            s32 id = entry->id;
            s32 is_done = 0;
            s32 *count = D_0042839C->chosen_count;
            if (D_0042839C->is_replacing == 0) {
                D_0042839C->chosen[*count] = id;
                if (++*count > 3) {
                    *count = 3;
                    is_done = 1;
                }
            } else {
                D_0042839C->chosen[*count] = id;
                is_done = 1;
            }
            play_sound(16);
            if (is_done) {
                play_sound(5);
                leave(task);
            }
        } else {
            if (problems & 1)
                refuse(task, 2);
            else if (problems & 2)
                refuse(task, 3);
            else if (problems & 4)
                refuse(task, 4);
        }
        return;
    }
    if (pressed & 0x8000) {
        func_00289280(0x3220, selected_id(), 0, 0x11403000);
        func_00289150(0);
        set_task_callback(task, func_00275D10);
        return;
    }
    if (pressed & 1) {
        u64 help = 0x0000400010040010;
        if (D_0042839C->mode == 1)
            help |= 0x0004004000000000;
        else
            help |= 0x0080000000000000;
        func_002BD7D0(help, 3);
        return;
    }
    if (repeated & 0x800) {
        if (func_00274200())
            play_sound(2);
    } else if (repeated & 0x400) {
        if (func_00274120())
            play_sound(2);
    } else {
        switch (repeated & 0xF0) {
        case 0x10:
            if (move_up())
                play_sound(2);
            break;
        case 0x40:
            if (move_down())
                play_sound(2);
            break;
        case 0x20:
            if (page_down())
                play_sound(2);
            break;
        case 0x80:
            if (page_up())
                play_sound(2);
            break;
        }
    }
    show_arrows();
}
