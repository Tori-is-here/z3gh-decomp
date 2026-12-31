#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **timelines;
} Bank;

typedef struct Entry {
    s32 unknown_00;
    Node *node;
    s32 unknown_08;
} Entry;

typedef struct Work {
    Bank *bank;
    u8 *textures;
    Node *background;
    Node *nodes[3];
    u8 unknown_0018[0x14];
    Node *cursor;
    u8 unknown_0030[0x10];
    Entry entries[8];
    void *menu;
    u8 unknown_00A4[0x1D];
    u8 count;
    u8 unknown_00C2[0x2];
    u8 state;
    u8 unknown_00C5[0x2];
    u8 index;
    s16 chosen[8];
} Work;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Work *work;
} Task;

typedef struct Save {
    u8 unknown_0000[0x90];
    u64 characters;
    u8 unknown_0098[0xC];
    u16 stages;
    u8 unknown_00A6[0xD61A];
} Save;

typedef struct Fighter {
    s8 character;
    u8 unknown_001[0xBBF];
} Fighter;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004283D8[2];
extern u64 D_0046A5B8[];
extern s32 D_0046A5C0[];
extern Save D_00543C90[2];
extern Fighter D_005793E0[];
extern u16 D_0058664E[], D_00586706[];
extern f32 D_004960D0[];
extern Node *acquire_render_record_node(void *, f32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_node_graph(Node *, s32);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern void set_resource_translation_context(u8 *, s32);
extern void func_00134600(f32 *, s32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00282270(void *, s64);
extern s8 func_00282AE0(void *);
extern s8 func_00282AF0(void *);
extern s16 func_00282B20(void *);
extern void func_00282B60(void *);
extern void func_00282E40(void *);
extern void func_002C89D0(Work *);
extern void func_002C9E10();
extern void func_002C9F40();
extern void func_002CA080();
extern void func_002CA1A0();

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node)
{
    if (node != NULL) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
}

static inline void draw_menu(Work *work)
{
    use_textures(work->textures, 0x2000);
    use_textures(work->textures, 0x2000);
    draw_node(work->background);
    func_002C89D0(work);
    flush_render_queue_records();
    func_00134600(NULL, 0);
}

static inline void merge_saves(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((D_004283D8[i] & 0x7FFF) == 4) {
            D_0046A5B8[0] |= D_00543C90[i].characters;
            D_0046A5C0[0] |= D_00543C90[i].stages;
        }
    }
}

static inline s32 is_pressed(s32 buttons)
{
    return (D_0058664E[0] | D_00586706[0]) & buttons;
}

static inline void play_sound(s32 sound)
{
    func_00145200(1, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(1, 0, sound, 0);
}

static inline void show_nodes(Work *work)
{
    Node **nodes[4] = {&work->nodes[0], &work->nodes[1], &work->cursor, &work->nodes[2]};
    s16 timelines[4] = {59, 61, 57, 83};
    s32 i;

    use_textures(work->textures, 0x2000);
    for (i = 0; i < 4; i++) {
        if (*nodes[i] != NULL)
            collect_render_node_graph(*nodes[i], 1);
        *nodes[i] = acquire_render_record_node(work->bank->timelines[timelines[i]], 0.0f);
    }
}

static inline void show_choice(Work *work, s32 index, u16 character)
{
    use_textures(work->textures, 0x2000);
    work->entries[(u8)index].node = acquire_render_record_node(work->bank->timelines[character + 86], 25.0f);
}

void func_002CA320(Task *task)
{
    Work *work = task->work;

    draw_menu(work);
    merge_saves();
    if (work->count > 1)
        func_00282270(work->menu, *(s64 *)D_0046A5B8);
    if (is_pressed(0x1000) && func_00282AF0(work->menu) == 4) {
        func_00282B60(work->menu);
        if (work->index != 0) {
            work->state = 0xD;
            set_task_callback(task, func_002CA1A0);
        } else {
            work->state = 0xF;
            show_nodes(work);
            set_task_callback(task, func_002CA080);
        }
        return;
    }
    if (func_00282AE0(work->menu) != 1)
        return;
    work->chosen[work->index] = func_00282B20(work->menu);
    D_005793E0[work->index].character = work->chosen[work->index];
    play_sound(1);
    show_choice(work, work->index, work->chosen[work->index]);
    func_00282E40(work->menu);
    work->index++;
    if (work->count > work->index) {
        work->state = 0xC;
        set_task_callback(task, func_002C9F40);
    } else {
        work->state = 0xE;
        show_nodes(work);
        set_task_callback(task, func_002C9E10);
    }
}
