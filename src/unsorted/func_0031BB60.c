#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Node Node;

typedef struct Archive {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Archive;

typedef struct Loader {
    u8 unknown_00[8];
    Archive *archive;
    u8 *textures;
} Loader;

typedef struct Work {
    Node *node;
    Node *background;
    u8 unknown_08[6];
    s8 is_forward;
    u8 unknown_0F;
    u8 cursor;
    u8 unknown_11[3];
    f32 timer;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern s8 D_0046A5D6[];
extern u16 D_0058664E[][0x5C];
extern u16 D_00586652[][0x5C];
extern u16 D_005866B2[][0x5C];
extern Loader *g_mode_reset_word_0042858C;
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(void *, f32);
extern Node *acquire_render_record_node(void *, f32);
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void func_0031B330(Task *);
extern void func_0031BA20(Task *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 id)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f)
        func_00145040(0, 0, id, 0);
}

static inline void show_model(Work *work)
{
    Loader *loader = g_mode_reset_word_0042858C;

    use_textures(loader->textures, 0x6000);
    if (work->node != 0)
        collect_render_node_graph(work->node, 1);
    work->node = build_render_node_from_source(loader->archive->sources[1], 0.0f);
    if (work->background != 0) {
        collect_render_node_graph(work->background, 1);
        work->background = 0;
    }
}

static inline void *get_timeline(Loader *loader, s32 index)
{
    return loader->archive->timelines[index];
}

static inline void show_cursor(Work *work)
{
    Loader *loader = g_mode_reset_word_0042858C;

    use_textures(loader->textures, 0x6000);
    if (work->background != 0)
        collect_render_node_graph(work->background, 1);
    work->background = acquire_render_record_node(get_timeline(loader, work->cursor + 14), 0.0f);
}

static inline void draw(Work *work)
{
    Loader *loader = g_mode_reset_word_0042858C;

    flush_render_queue_records();
    func_00134600(0, 0);
    use_textures(loader->textures, 0x6000);
    if (work->node != 0) {
        advance_render_animation_node(work->node, 1.0f);
        collect_render_queue_records(work->node);
    }
    if (work->background != 0) {
        advance_render_animation_node(work->background, 1.0f);
        collect_render_queue_records(work->background);
    }
}

void func_0031BB60(Task *task)
{
    Work *work = task->work;
    s32 pad = D_0046A5D6[0];

    if (D_0058664E[pad][0] & 0x4000) {
        if (work->cursor == 1) {
            work->timer = 20.0f;
            work->is_forward = 0;
            show_model(work);
            set_task_callback(task, func_0031B330);
        } else {
            work->timer = 20.0f;
            work->is_forward = 1;
            show_model(work);
            set_task_callback(task, func_0031BA20);
        }
        play_sound(0x16);
    } else if (D_0058664E[pad][0] & 0x1000) {
        work->timer = 20.0f;
        work->is_forward = 0;
        show_model(work);
        set_task_callback(task, func_0031B330);
        play_sound(0x16);
    } else if ((D_00586652[pad][0] | D_005866B2[pad][0]) & 0x50) {
        if (work->cursor)
            work->cursor = 0;
        else
            work->cursor = 1;
        play_sound(2);
        show_cursor(work);
    }
    draw(work);
}
