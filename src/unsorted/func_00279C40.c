#include "m2c_prelude.h"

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
    u8 unknown_060[8];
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

typedef struct Entry {
    u8 unknown_00[0xD];
    u8 limit;
    u8 unknown_0E[0x1A];
} Entry;

typedef struct Pad {
    u8 unknown_00[0xE];
    u16 pressed;
    u8 unknown_10[2];
    u16 directions;
    u8 unknown_14[0x5E];
    u16 stick;
    u8 unknown_74[0x44];
} Pad;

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
extern Pad g_pads[];
extern f32 D_004960D0[];
extern f32 D_004960D4[];
extern s8 D_0040BE60[2][28];
extern s32 D_0040BEA0[2][28];
extern Save D_00543C90[];
extern Entry D_00496120[];
extern void func_00278AC0(void);
extern void func_002787C0(void);
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern u32 advance_pseudorandom_state(s32);
extern s32 func_00271500(void);
extern void func_00271520(s32, s32);
extern void func_00271510(s32);
extern s32 func_00271470(s32);
extern void func_00271A40(Save *, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s8);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void func_00277ED0(void);
extern void func_002895D0(s32);
extern void func_002895F0(s32, s32);
extern void func_002BD7D0(u64, s32);
extern void func_00279880(Task *);
extern void func_00279640(Task *);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f)
        func_00145040(0, 0, sound, 0);
}

static inline void set_panel(s32 index, s32 motion)
{
    Panel *panel = &D_004283A8->panels[index];
    panel->time = 0;
    panel->motion = motion;
}

static inline void open_answer(void)
{
    Panel *panel = &D_004283A8->panels[6];
    panel->time = 0;
    panel->motion = 8;
    panel->pages[0] = 0x32;
    panel->pages[1] = 0x31;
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

static inline void set_step(Task *task, void (*step)(Task *))
{
    task->step = step == 0 ? 0 : step;
}

/* Handles the question in the skill shop whether to buy the chosen skill. */
void func_00279C40(Task *task)
{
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
    D_004283A8->panels[6].time++;
    D_004283A8->panels[7].time++;
    D_004283A8->panels[8].time++;
    D_004283A8->panels[9].time++;
    func_002787C0();
    directions = (g_pads[0].directions | g_pads[0].stick) | (g_pads[1].directions | g_pads[1].stick);
    pressed = g_pads[0].pressed | g_pads[1].pressed;
    if (pressed & 0x1000) {
        open_answer();
        set_panel(7, 0x34);
        set_panel(8, 0x37);
        say(16);
        set_step(task, func_00279880);
        play_sound(0x16);
        return;
    }
    if (pressed & 0x4000) {
        void (*step)(Task *);
        s32 question;
        s32 answer;
        open_answer();
        if (work->is_refused != 0) {
            question = 0x34;
            answer = 0x37;
            say(16);
            step = func_00279880;
            play_sound(0x16);
        } else {
            Item *item;
            Save *save;
            s32 count;
            s32 amount;
            question = 0x35;
            answer = 0x37;
            say(12);
            func_00277ED0();
            item = D_004283A8->items[D_004283A8->selected];
            amount = item->price / 100;
            func_002895D0(amount < 100 ? 100 : amount);
            func_002895F0(D_004283A8->money, D_004283A8->money - item->price);
            D_004283A8->money -= item->price;
            save = &D_00543C90[D_004283A8->slot];
            save->money = D_004283A8->money;
            save->spent += item->price / 100;
            if (save->spent < 0)
                save->spent = 0x7FFFFFFF;
            count = save->counts[item->id];
            if (count == 0)
                D_004283A8->is_new = 1;
            else
                D_004283A8->is_new = 0;
            if (count < D_00496120[item->id].limit)
                count++;
            save->counts[item->id] = count;
            D_004283A8->bought++;
            func_00271510(1);
            func_00271A40(save, item->id);
            play_sound(3);
            if (item->kind == 0x242) {
                step = func_00279640;
            } else {
                D_004283A8->face = func_00271470(D_004283A8->slot);
                item->flags |= 1;
                item->flags &= ~2;
                item->flags &= ~4;
                step = func_00279880;
            }
        }
        set_panel(7, question);
        set_panel(8, answer);
        set_step(task, step);
        return;
    }
    if (pressed & 1) {
        func_002BD7D0(0x80000 | ((u64)0x800040 << 32), 3);
        return;
    }
    switch (directions & 0xF0) {
    case 0x10:
        work->is_refused ^= 1;
        play_sound(2);
        break;
    case 0x40:
        work->is_refused ^= 1;
        play_sound(2);
        break;
    }
}
