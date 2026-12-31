#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x30];
    void *record;
} Node;

typedef struct Scene {
    u8 unknown_00[0xC];
    Node *nodes[11];
    s32 unknown_38;
    u8 flags;
} Scene;

typedef struct Source {
    u8 unknown_00[0x14];

    struct {
        u8 unknown_00[8];
        s32 source;
    } *data;
} Source;

typedef struct Work {
    u8 unknown_00[8];
    Source *source;
    u8 *textures;
} Work;

extern Work *D_004283B8;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void render_record_if_active(void *);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern s32 func_00230260(Node *);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(s32, f32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_00283B30(Scene *scene)
{
    Work *work = D_004283B8;
    Node *nodes[11] = {0};
    Node *node;
    s32 i;

    nodes[0] = scene->nodes[0];
    nodes[1] = scene->nodes[1];
    nodes[2] = scene->nodes[2];
    nodes[3] = scene->nodes[3];
    nodes[4] = scene->nodes[4];
    nodes[5] = scene->nodes[5];
    nodes[6] = scene->nodes[6];
    nodes[7] = scene->nodes[7];
    nodes[8] = scene->nodes[8];
    nodes[9] = scene->nodes[9];
    nodes[10] = scene->nodes[10];
    use_textures(work->textures, 0x2000);
    for (i = 0; i < 11; i++) {
        node = nodes[i];
        if (node == scene->nodes[6] && !(scene->flags & 1) && func_00230260(node) == 0xFF) {
            collect_render_node_graph(node, 1);
            node = scene->nodes[6] = build_render_node_from_source(work->source->data->source, 0.0f);
            scene->flags |= 1;
        }
        if (node != 0) {
            advance_render_animation_node(node, 1.0f);
            if (i == 0)
                render_record_if_active(node->record);
            else
                collect_render_queue_records(node);
        }
    }
    flush_render_queue_records();
    func_00134600(0, 0);
}
