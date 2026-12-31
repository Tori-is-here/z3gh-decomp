#include "m2c_prelude.h"

typedef struct Panel {
    u32 flags;
    u8 unknown_04[0x2C];
    f32 time;
    u8 unknown_34[0x1AC];
} Panel;

typedef struct Slot {
    u8 unknown_00[0x3E];
    s16 x;
    s16 unknown_40;
    s16 y;
    u8 unknown_44[0x19C];
} Slot;

typedef struct Work {
    u8 unknown_000[0xF20];
    s8 order[0x158];
    s32 is_open;
    u8 unknown_107C[0x34];
    u32 flags;
    s32 targets[2];
} Work;

typedef struct RenderData {
    u8 unknown_0000[0x8918];
    s32 count;
    u8 unknown_891C[0x10];
    s32 is_paused;
    u8 unknown_8930[0x54];
    s16 unknown_8984;
} RenderData;

extern Work *D_00427A04;
extern RenderData *g_render_data_base;
extern void *memcpy(void *, const void *, u32);
extern void func_0021D470(void);
extern void push_render_state_record(void *);
extern void load_default_render_state_record(void *);
extern void func_0021D690(void);
extern void func_00243CB0(void);
extern void pop_render_state_record(void);

static inline s32 find_target(s32 target)
{
    Work *work = D_00427A04;
    s32 i;

    for (i = 0; i < g_render_data_base->count; i++) {
        if (work->order[i] == target)
            return i;
    }
    return -1;
}

static inline Panel *get_panel(Work *work, s32 index)
{
    return index == -1 ? 0 : (Panel *)((u8 *)work + index * 0x1E0 + 0x110);
}

static inline void swap_bars(s32 a, s32 b)
{
    u8 saved[100];
    Work *work = D_00427A04;
    s32 first = work->order[a];
    u8 *from = (u8 *)get_panel(work, first);
    s8 *other = (s8 *)(b + (s32)work) + 0xF20;
    u8 *to = (u8 *)get_panel(D_00427A04, *other);

    memcpy(saved, from + 0x4C, 100);
    memcpy(from + 0x4C, to + 0x4C, 100);
    memcpy(to + 0x4C, saved, 100);
    from = (u8 *)D_00427A04 + first * 0x1E0 + 0x8A0;
    to = (u8 *)D_00427A04 + *other * 0x1E0 + 0x8A0;
    memcpy(saved, from + 0x4C, 100);
    memcpy(from + 0x4C, to + 0x4C, 100);
    memcpy(to + 0x4C, saved, 100);
    work->order[a] = *other;
    *other = first;
}

void func_0021DD30(void)
{
    Work *work = D_00427A04;
    Slot *left;
    Slot *right;
    Panel *panel;
    s32 first;
    s32 second;
    s32 i;
    s16 x;
    s16 y;

    if (g_render_data_base->is_paused != 0)
        return;
    if ((work->flags & 4) && g_render_data_base->unknown_8984 == 0) {
        for (i = 0; i < 2; i++) {
            panel = get_panel(D_00427A04, find_target(work->targets[i]));
            panel->flags |= 0x80;
        }
        work->flags ^= 4;
        work->flags |= 8;
    }
    if (work->flags & 8) {
        first = find_target(work->targets[0]);
        second = find_target(work->targets[1]);
        left = &((Slot *)D_00427A04)[first];
        right = &((Slot *)D_00427A04)[second];
        panel = get_panel(D_00427A04, first);
        if ((panel->flags & 0x80) && !(panel->time <= 50.0f)) {
            swap_bars(first, second);
            work->flags ^= 8;
        } else {
            x = left->x;
            y = left->y;
            left->x = right->x;
            left->y = right->y;
            right->x = x;
            right->y = y;
        }
    }
    if (work->is_open != 0)
        func_0021D470();
    push_render_state_record(0);
    load_default_render_state_record(0);
    func_0021D690();
    func_00243CB0();
    pop_render_state_record();
    memcpy((u8 *)work + 0x790, work, 0x790);
}
