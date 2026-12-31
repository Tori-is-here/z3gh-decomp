#include "m2c_prelude.h"
typedef struct Node Node;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Panel {
    u8 unknown_00[4];
    s8 side;
    u8 unknown_05[0xF];
    Node *nodes_14[3];
    s32 unknown_20[4];
    Node *nodes_30[3];
} Panel;

typedef struct Work {
    u8 unknown_00[8];
    Resource *resource;
    u8 *textures;
} Work;

extern Work *g_mode_reset_word_004283BC;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(Node *, s32);
extern Node *acquire_render_record_node(s32, f32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_00286D90(Panel *panel)
{
    Work *work = g_mode_reset_word_004283BC;
    s16 indices[5][2] = {{1, 3}, {5, 7}, {9, 11}, {46, 52}, {49, 55}};
    s16 side = panel->side;

    use_textures(work->textures, 0x6000);
    if (panel->nodes_14[0] != 0)
        collect_render_node_graph(panel->nodes_14[0], 1);
    panel->nodes_14[0] = acquire_render_record_node(work->resource->records[indices[0][side]], 0.0f);
    if (panel->nodes_14[1] != 0) {
        collect_render_node_graph(panel->nodes_14[1], 1);
        panel->nodes_14[1] = acquire_render_record_node(work->resource->records[indices[1][side]], 0.0f);
    }
    if (panel->nodes_14[2] != 0) {
        collect_render_node_graph(panel->nodes_14[2], 1);
        panel->nodes_14[2] = acquire_render_record_node(work->resource->records[indices[2][side]], 0.0f);
    }
    if (panel->nodes_30[0] != 0) {
        collect_render_node_graph(panel->nodes_30[0], 1);
        panel->nodes_30[0] = acquire_render_record_node(work->resource->records[indices[3][side]], 0.0f);
    }
    if (panel->nodes_30[1] != 0) {
        collect_render_node_graph(panel->nodes_30[1], 1);
        panel->nodes_30[1] = acquire_render_record_node(work->resource->records[indices[4][side]], 0.0f);
    }
    if (panel->nodes_30[2] != 0) {
        collect_render_node_graph(panel->nodes_30[2], 1);
        panel->nodes_30[2] = 0;
    }
}
