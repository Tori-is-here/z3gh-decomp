#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u8 reserved[0x14];
    void **models;
    void *table_18;
    void **tracks;
} DemoGraph;

typedef struct {
    void *requests[2];
    void *request_8; DemoGraph *graph;
    s32 context;
    void *task;
} DemoOwner;

typedef struct {
    void *main_node;
    void *last_nodes[2];
    void *model_node;
    void *side_nodes[3];
    void *loop_nodes[4];
    void *pair_nodes[2];
    void *extra_nodes[2];
    void *reserved_3c;
    void *last_track; void *new_node; s32 new_word;
} DemoNodes;

extern DemoOwner *g_mode_reset_word_00428388;
extern s32 D_004282F8, D_004282FC, D_00428300, D_00427EB8;
void set_resource_translation_context(s32, s32);
void *acquire_render_record_node(void *, f32);
void *build_render_node_from_source(void *, f32);

static inline void select_context(DemoOwner *owner)
{
    s32 context = owner->context;
    D_004282F8 = context;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x1000);
    D_00427EB8 = 0;
}

void func_0026BF70(DemoNodes *nodes)
{
    DemoOwner *owner;
    DemoOwner *sequence_owner;
    s32 index;
    owner = g_mode_reset_word_00428388;
    select_context(owner);
    nodes->main_node = acquire_render_record_node(owner->graph->tracks[0], 0.0f);
    nodes->pair_nodes[0] = acquire_render_record_node(owner->graph->tracks[9], 0.0f);
    nodes->pair_nodes[1] = acquire_render_record_node(owner->graph->tracks[12], 0.0f);
    owner = g_mode_reset_word_00428388;
    select_context(owner);
    nodes->model_node = build_render_node_from_source(owner->graph->models[0], 0.0f);
    nodes->side_nodes[0] = acquire_render_record_node(owner->graph->tracks[46], 0.0f);
    nodes->side_nodes[1] = acquire_render_record_node(owner->graph->tracks[42], 0.0f);
    nodes->side_nodes[2] = acquire_render_record_node(owner->graph->tracks[44], 0.0f);
    nodes->new_node = acquire_render_record_node(owner->graph->tracks[52], 0.0f);
    nodes->new_word = 0;
    sequence_owner = g_mode_reset_word_00428388;
    select_context(sequence_owner);
    nodes->extra_nodes[0] = acquire_render_record_node(sequence_owner->graph->tracks[15], 0.0f);
    nodes->extra_nodes[1] = acquire_render_record_node(sequence_owner->graph->tracks[18], 0.0f);
    for (index = 0; index < 4; index++) {
        nodes->loop_nodes[index] =
            acquire_render_record_node(sequence_owner->graph->tracks[index + 24], 0.0f);
    }

    nodes->last_track = acquire_render_record_node(sequence_owner->graph->tracks[28], 0.0f);
    owner = g_mode_reset_word_00428388;
    select_context(owner);
    nodes->last_nodes[0] = acquire_render_record_node(owner->graph->tracks[6], 0.0f);
    nodes->last_nodes[1] = acquire_render_record_node(owner->graph->tracks[3], 0.0f);
}
