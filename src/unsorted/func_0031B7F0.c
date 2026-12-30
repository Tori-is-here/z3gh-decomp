#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;
typedef struct Resources {
    u8 unknown_00[8];
    void *next;
    void *current;
} Resources;
typedef struct ModelFile {
    u8 unknown_00[0x14];
    Resources *resources;
} ModelFile;
typedef struct Loader {
    u8 unknown_00[8];
    ModelFile *models;
    u8 *textures;
} Loader;
typedef struct Work {
    Node *node;
    Node *background;
    u8 unknown_08[0xC];
    f32 timer;
} Work;
typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern Loader *g_mode_reset_word_0042858C;
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(void *, f32);
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void func_0031B6B0(Task *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void show_next_model(Work *work)
{
    Loader *loader = g_mode_reset_word_0042858C;

    use_textures(loader->textures, 0x6000);
    if (work->node != 0)
        collect_render_node_graph(work->node, 1);
    work->node = build_render_node_from_source(loader->models->resources->current, 0.0f);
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

void func_0031B7F0(Task *task)
{
    Work *work = task->work;

    work->timer -= D_0042803C;
    if (work->timer <= 0.0f) {
        work->timer = 20.0f;
        show_next_model(work);
        set_task_callback(task, func_0031B6B0);
    }
    draw(work);
}
