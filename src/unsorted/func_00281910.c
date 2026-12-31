#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Source {
    u8 unknown_00[0x14];
    void **nodes;
} Source;

typedef struct Screen {
    u8 unknown_00[8];
    Source *source;
    u8 *textures;
} Screen;

typedef struct Work {
    s8 state;
    s8 loaded;
    u8 unknown_02[2];
    s8 character;
    s8 costume;
    u8 flags;
    u8 second_player;
    u8 unknown_08;
    s8 count;
    u8 kind;
    u8 unknown_0B;
    u8 level;
    u8 unknown_0D[3];
    s64 available;
    s64 shown;
    u64 allowed;
    void *ring;
    u8 unknown_2C[8];
    void *request;
    u8 unknown_38[0x18];
    void *node;
    u8 unknown_54[0x24];
    void *save;
} Work;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern Screen *g_mode_reset_word_004283B0;
extern u16 D_0058664E[], D_00586706[];
extern s8 D_0046A5B1[], D_0046A5CC[];
extern void set_resource_translation_context(u8 *, s32);
extern void func_0027F2A0(s32);
extern void func_00304180(void *, s64);
extern void func_002BD7D0(u64, u8);
extern void func_0027FCA0(Work *);
extern void func_0027F4B0(Work *);
extern void func_002F3170(void *, s32, s32, s32);
extern void func_00304330(void *);
extern void *func_00288010(Work *, u8, u8);
extern void *func_002ECB90(Work *, s8);
extern void *func_0031C370(void *, s16);
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_00281470(void *);
extern void func_00281810(void *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void show_all(Work *work)
{
    if (work->available != work->shown) {
        s64 shown = work->shown;
        s64 available;
        s32 count, i;

        work->available = shown & work->allowed;
        work->shown = shown & work->allowed;
        count = 0;
        available = work->available;
        for (i = 0; i < 39; i++) {
            if (available & ((s64)1 << i))
                count++;
        }
        work->count = count;
        func_0027F2A0(1);
        func_00304180(work->ring, work->available);
    }
}

static inline void load_node(Work *work)
{
    s32 side = work->second_player ? 2 : 3;
    Screen *screen = g_mode_reset_word_004283B0;

    if (work->loaded == 1) {
        work->loaded = 2;
        use_textures(screen->textures, 0x3000);
        if (work->node)
            collect_render_node_graph(work->node, 1);
        work->node = build_render_node_from_source(screen->source->nodes[side], 0.0f);
    }
}

void func_00281910(u8 *task)
{
    Work *work = *(Work **)(task + 0x30);
    u16 pressed;
    u8 pads;

    if (work->state == 4)
        show_all(work);
    pressed = 0;
    pads = 0;
    if (work->flags & 2) {
        pads |= 1;
        pressed |= D_0058664E[0];
    }
    if (work->flags & 4) {
        pads |= 2;
        pressed |= D_00586706[0];
    }
    switch (work->kind) {
    case 1:
        if (pressed & 1) {
            func_002BD7D0(0x0080004800040000, pads);
            pressed = 0;
        }
    case 7:
        if (pressed & 1)
            func_002BD7D0(0x0080004800040000, pads);
        break;
    case 3:
        if (pressed & 1)
            func_002BD7D0(0x0082004800040000, pads);
        break;
    case 6:
        if (pressed & 1)
            func_002BD7D0(0x0080004800040000, pads);
        break;
    case 5:
        if (pressed & 1) {
            if (D_0046A5CC[0] == 1 || D_0046A5CC[0] == 2)
                func_002BD7D0(0x0080004802040200, pads);
            else
                func_002BD7D0(0x0080004802040008, pads);
        }
        break;
    default:
        if (pressed & 1)
            func_002BD7D0(0x0082004802040000, pads);
        break;
    }
    func_0027FCA0(work);
    func_0027F4B0(work);
    if (work->flags & 8) {
        set_task_callback(task, func_00281470);
        work->state = 5;
        load_node(work);
        return;
    }
    if (work->state == 6) {
        load_node(work);
        set_task_callback(task, func_00281810);
        return;
    }
    if (work->state == 4)
        return;
    if (work->state == 5) {
        load_node(work);
        switch (work->kind) {
        case 2:
        case 3:
        case 4:
            func_002F3170(work->save, D_0046A5B1[0], D_0046A5CC[0], work->second_player);
            func_00304330(work->ring);
            work->request = func_00288010(work, work->level, work->kind);
            break;
        case 5:
            func_002F3170(work->save, D_0046A5B1[0], D_0046A5CC[0], work->second_player);
            func_00304330(work->ring);
            work->request = func_002ECB90(work, 0);
            break;
        case 7:
            work->request = func_0031C370(work->save, work->character);
            break;
        case 0:
        case 1:
        case 6:
            break;
        }
        set_task_callback(task, func_00281470);
    }
}
