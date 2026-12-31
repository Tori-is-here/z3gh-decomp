#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Panel {
    s32 motion;
    s32 unknown_04;
    s32 time;
    s32 unknown_0C;
    s32 pages[2];
    u8 unknown_18[0x18];
} Panel;

typedef struct Item {
    s32 kind;
    s32 id;
    s32 price;
    s32 unknown_0C;
    s32 flags;
} Item;

typedef struct Scene {
    u8 unknown_000[0x50];
    s32 slot;
    u8 unknown_054[8];
    s32 bought;
    s32 page;
    s32 first;
    s32 selected;
    u8 unknown_06C[4];
    s32 money;
    s32 face;
    s32 is_new;
    u8 unknown_07C[0x144];
    Item *items[5];
    Panel panels[11];
} Scene;

typedef struct Save {
    u8 unknown_0000[0x98];
    s32 money;
    s32 spent;
    u8 unknown_00A0[0xD3BD];
    u8 counts[0x263];
} Save;

typedef struct Work {
    s32 unknown_00;
    s32 unknown_04;
    s32 is_refused;
} Work;

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*step)(struct Task *);
    u8 unknown_20[0x10];
    Work work;
} Task;

extern Scene *D_004283A8;
extern f32 D_004960D0[];
extern f32 D_004960D4[];
extern s8 D_0040BE60[2][28];
extern s32 D_0040BEA0[2][28];
extern Save D_00543C90[];
extern void func_00278AC0(void);
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern u32 advance_pseudorandom_state(s32);
extern s32 func_00271500(void);
extern void func_00271520(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s8);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern s32 func_00277500(void);
extern s32 func_002772C0(s32);
extern s32 func_00277050(s32);
extern void func_00289280(s32, s32, s32, s32);
extern void func_00289150(s32);
extern void func_002793A0();
extern void func_00279A60();
extern void func_002794E0();
extern u16 D_0058664C[], D_00586704[], D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[],
    D_0058676A[];
extern void func_002BD7D0(u64, s32);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void set_panel(s32 index, s32 motion)
{
    Panel *panel = &D_004283A8->panels[index];
    panel->time = 0;
    panel->motion = motion;
}

static inline void open_question(void)
{
    Panel *panel = &D_004283A8->panels[6];
    panel->time = 0;
    panel->motion = 7;
    panel->pages[0] = 0x30;
    panel->pages[1] = 0x2F;
}

static inline void say(s32 kind)
{
    s32 line = advance_pseudorandom_state(0x20) & 3;
    Panel *panel = &D_004283A8->panels[1];
    s32 audio;
    panel->pages[0] = D_0040BE60[(u8)func_00271500()][kind + line];
    func_00271520(1, D_0040BE60[(u8)func_00271500()][kind + line]);
    audio = D_0040BEA0[(u8)func_00271500()][kind + line];
    set_audio_route_gain(1, D_004960D4[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, audio | 0x20000, 0);
}

static inline s32 move_up(void)
{
    s32 moved;
    if (--D_004283A8->selected < 0) {
        D_004283A8->selected = 0;
        if (--D_004283A8->first < 0) {
            D_004283A8->first = 0;
            moved = 0;
        } else
            moved = 1;
    } else
        moved = 1;
    return moved;
}

static inline void change_arrow(Panel *arrow, s32 from, s32 to)
{
    if (arrow->motion == from) {
        arrow->motion = to;
        arrow->time = 0;
    }
}

static inline void show_arrows(void)
{
    Item *next = D_004283A8->items[4];
    Panel *arrow = &D_004283A8->panels[3];
    if (D_004283A8->first == 0)
        change_arrow(arrow, 0x2B, 0x2D);
    else
        change_arrow(arrow, 0x2D, 0x2B);
    arrow = &D_004283A8->panels[4];
    if (next != 0 && next->id > 0)
        change_arrow(arrow, 0x2E, 0x2C);
    else
        change_arrow(arrow, 0x2C, 0x2E);
}

/* Main step of the shop: moves in the list, changes the page, buys or leaves. */
void func_0027A4A0(Task *task)
{
    s32 page;
    Work *work = &task->work;
    s32 directions;
    s32 pressed;
    D_004283A8->panels[0].time++;
    D_004283A8->panels[1].time++;
    D_004283A8->panels[2].time++;
    D_004283A8->panels[3].time++;
    D_004283A8->panels[4].time++;
    D_004283A8->panels[5].time++;
    D_004283A8->panels[10].time++;
    func_00278AC0();
    directions = (D_00586652[0] | D_005866B2[0]) | (D_0058670A[0] | D_0058676A[0]);
    pressed = D_0058664E[0] | D_00586706[0];
    page = D_004283A8->page;
    if (pressed & 0x1000) {
        play_sound(5);
        if (D_004283A8->bought > 0)
            say(20);
        else
            say(24);
        set_task_callback(task, func_002793A0);
        return;
    }
    if (pressed & 0x4000) {
        Item *item = D_004283A8->items[D_004283A8->selected];
        if (item == 0) {
            play_sound(6);
        } else {
            if (!(item->flags & 1)) {
                if (D_004283A8->money < item->price) {
                    say(4);
                    play_sound(6);
                } else {
                    play_sound(0x15);
                    open_question();
                    set_panel(7, 0x33);
                    set_panel(8, 0x36);
                    set_panel(9, 10);
                    say(8);
                    work->is_refused = 0;
                    set_task_callback(task, func_00279A60);
                }
            } else {
                play_sound(6);
            }
        }
        return;
    }
    if (pressed & 0x8000) {
        Item *item = D_004283A8->items[D_004283A8->selected];
        if (item != 0 && item->kind != 0x242) {
            func_00289280(0x3220, item->id, 0, 0x11403000);
            func_00289150(D_00543C90[D_004283A8->slot].counts[item->id] == 0);
            set_task_callback(task, func_002794E0);
        }
        return;
    }
    if (pressed & 1) {
        func_002BD7D0(0x0080404008040000, 3);
        return;
    }
    switch (directions & 0xCF0) {
    case 0x10:
        if (move_up())
            play_sound(2);
        break;
    case 0x40:
        if (func_00277500())
            play_sound(2);
        break;
    case 0x80:
        if (page - 1 >= 0) {
            D_004283A8->page = page - 1;
            D_004283A8->selected = 0;
            D_004283A8->first = 0;
            play_sound(2);
        }
        break;
    case 0x20:
        if (page + 1 < 5) {
            D_004283A8->page = page + 1;
            D_004283A8->selected = 0;
            D_004283A8->first = 0;
            play_sound(2);
        }
        break;
    case 0x800:
        if (func_002772C0((D_0058664C[0] | D_00586704[0]) & 0x300))
            play_sound(2);
        break;
    case 0x400:
        if (func_00277050((D_0058664C[0] | D_00586704[0]) & 0x300))
            play_sound(2);
        break;
    }
    show_arrows();
}
