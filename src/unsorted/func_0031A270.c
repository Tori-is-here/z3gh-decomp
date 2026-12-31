#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;

typedef struct Panel {
    u8 unknown_00[8];
    s32 source;
} Panel;

typedef struct Assets {
    u8 unknown_00[0x14];
    Panel *panel;
} Assets;

typedef struct Work {
    Assets *assets;
    u8 *textures;
    Node *node;
    f32 time;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_0042857C, D_00428584;
extern void advance_render_animation_node(Node *, f32);
extern Node *build_render_node_from_source(s32, f32);
extern void collect_and_render_records_for_node(Node *);
extern void collect_render_node_graph(Node *, s32);
extern void func_0031A1B0(void *);
extern s32 query_sofdec_playback_state(s32);
extern void set_resource_translation_context(u8 *, s32);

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
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_and_render_records_for_node(node);
    }
}

/* Waits for the end of the film, then shows the next picture. */
void func_0031A270(Task *task)
{
    Work *work = &task->work;
    Node *node = task->work.node;

    use_textures(task->work.textures, 0x3000);
    draw_node(node);
    work->time += D_0042803C;
    if (D_0042857C < 0) {
        if (D_00428584 == 0 && work->time < 14116.0f)
            return;
    } else {
        switch (query_sofdec_playback_state(D_0042857C)) {
        case 1:
        case 2:
            return;
        }
    }
    if (work->node != 0)
        collect_render_node_graph(work->node, 1);
    work->node = build_render_node_from_source(work->assets->panel->source, 0.0f);
    work->time = 0.0f;
    set_task_callback(task, func_0031A1B0);
}
