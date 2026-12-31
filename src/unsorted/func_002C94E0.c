#include "m2c_prelude.h"
typedef struct Node Node;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Panel {
    Resource *resource;
    u8 *textures;
    s32 unknown_08;
    Node *nodes_0C[6];
    s32 unknown_24;
    Node *nodes_28[5];
} Panel;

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

void func_002C94E0(Panel *panel)
{
    Node **nodes[9] = {0};
    s32 i;

    nodes[0] = &panel->nodes_0C[0];
    nodes[1] = &panel->nodes_0C[1];
    nodes[2] = &panel->nodes_0C[2];
    nodes[3] = &panel->nodes_0C[3];
    nodes[4] = &panel->nodes_0C[4];
    nodes[5] = &panel->nodes_0C[5];
    nodes[6] = &panel->nodes_28[1];
    nodes[7] = &panel->nodes_28[0];
    nodes[8] = &panel->nodes_28[2];
    {
        s16 indices[9] = {3, 5, 7, 9, 14, 55, 11, 48, 38};

        use_textures(panel->textures, 0x2000);
        for (i = 0; i < 9; i++) {
            if (*nodes[i] != 0)
                collect_render_node_graph(*nodes[i], 1);
            *nodes[i] = acquire_render_record_node(panel->resource->records[indices[i]], 0.0f);
        }
    }
    use_textures(panel->textures, 0x2000);
    if (panel->nodes_28[3] != 0) {
        collect_render_node_graph(panel->nodes_28[3], 1);
        panel->nodes_28[3] = acquire_render_record_node(panel->resource->records[32], 0.0f);
    }
    if (panel->nodes_28[4] != 0) {
        collect_render_node_graph(panel->nodes_28[4], 1);
        panel->nodes_28[4] = acquire_render_record_node(panel->resource->records[33], 0.0f);
    }
}
