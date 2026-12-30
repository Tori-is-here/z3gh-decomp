#include "scene_effect_render_node_setup.h"
#include <stdint.h>
#include "render_node_graph.h"
#include "render_state_stack.h"
#include "resource_translation_context.h"
extern uint32_t D_004282F8;
extern uint32_t D_00428300;
extern uint32_t D_004282FC;
extern uint32_t D_00427EB8;

void initialize_scene_effect_render_nodes(SceneEffectRenderContext *context)
{
    void **fields[7] = {0};
    int i;
    fields[0] = (void **)(&context->scene_nodes_08_17[3]);
    fields[1] = (void **)(&context->scene_nodes_08_17[2]);
    fields[2] = (void **)(&context->scene_nodes_08_17[1]);
    fields[3] = (void **)(&context->scene_nodes_08_17[4]);
    fields[4] = (void **)(((char *)context) + 0x30);
    fields[5] = (void **)(((char *)context) + 0x28);
    fields[6] = (void **)(((char *)context) + 0x2C);
    {
        int16_t initial_indices[7] = {11, 10, 1, 3, 5, 7, -1};
        uint32_t resource_header = context->resource_header;
        D_004282F8 = resource_header;
        D_00428300 = 0x1000;
        D_004282FC = 0;
        set_resource_translation_context((const void *)resource_header, 0x1000);
        D_00427EB8 = 0;
        for (i = 0; i < 7; i++) {
            RenderRecordNode *previous = *fields[i];
            if (previous != 0)
                collect_render_node_graph(previous, 1);
            if (initial_indices[i] != -1) {
                if (i < 2) {
                    const uint8_t *owner = (const uint8_t *)context->track_owner;
                    const uint32_t *table = *((const uint32_t **)(owner + 0x1c));
                    *fields[i] = acquire_render_record_node((void *)table[initial_indices[i]], 0.0f);
                } else {
                    const uint8_t *owner = (const uint8_t *)context->track_owner;
                    const uint32_t *table = *((const uint32_t **)(owner + 0x14));
                    *fields[i] = build_render_node_from_source(
                        (const RenderGraphSourceNode *)table[initial_indices[i]], 0.0f);
                }
            } else {
                *fields[i] = 0;
            }
        }
    }
}
