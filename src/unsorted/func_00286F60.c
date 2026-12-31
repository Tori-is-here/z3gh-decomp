#include "m2c_prelude.h"

typedef struct Node Node;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Panel {
    u8 unknown_00;
    u8 kind;
    u8 unknown_02[2];
    s8 side;
    u8 unknown_05[0xF];
    Node *unknown_14;
    Node *nodes_18[3];
    Node *nodes_24[3];
    Node *nodes_30[2];
} Panel;

typedef struct Work {
    u8 unknown_00[8];
    Resource *resource;
    u8 *textures;
} Work;

extern Work *g_mode_reset_word_004283BC;
extern Node *acquire_render_record_node(s32, f32);
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_00286F60(Panel *panel)
{
    Work *work = g_mode_reset_word_004283BC;
    s16 indices[9][2] = {{0, 2}, {33, 40}, {34, 41}, {35, 42}, {4, 6}, {8, 10}, {36, 43}, {44, 50}, {47, 53}};
    s16 side = panel->side;

    use_textures(work->textures, 0x6000);
    panel->unknown_14 = acquire_render_record_node(work->resource->records[indices[0][side]], 0.0f);
    panel->nodes_24[0] = acquire_render_record_node(work->resource->records[indices[1][side]], 0.0f);
    panel->nodes_24[1] = acquire_render_record_node(work->resource->records[indices[2][side]], 0.0f);
    panel->nodes_24[2] = acquire_render_record_node(work->resource->records[indices[3][side]], 0.0f);
    if (panel->kind == 2) {
        panel->nodes_18[0] = acquire_render_record_node(work->resource->records[indices[4][side]], 0.0f);
        panel->nodes_18[1] = acquire_render_record_node(work->resource->records[indices[5][side]], 0.0f);
        panel->nodes_18[2] = acquire_render_record_node(work->resource->records[indices[6][side]], 0.0f);
        panel->nodes_30[0] = acquire_render_record_node(work->resource->records[indices[7][side]], 0.0f);
        panel->nodes_30[1] = acquire_render_record_node(work->resource->records[indices[8][side]], 0.0f);
    } else {
        panel->nodes_18[0] = 0;
        panel->nodes_18[1] = 0;
        panel->nodes_18[2] = 0;
        panel->nodes_30[0] = 0;
        panel->nodes_30[1] = 0;
    }
}
