#include "results_panel_task.h"
#include "task_callback.h"

extern void func_0025CE10(PanelTask *);
extern void func_0025C800(PanelRenderTask *);

typedef struct { u8 pad0[0x30]; RenderNode *f30; } Gen0;
void func_0025D2D0(PanelTask *task)
{
    PanelAssets *assets = D_00427A04;
    PanelState *state = &task->state;
    PanelNodes *nodes = &state->render_task->nodes;
    s32 paused;
    RenderNode *node;
    PanelRenderTask *render_task;
    PanelResources *bank;
    s32 scale;
    u32 index;
    if (D_00428160 != 0)
        paused = D_00428160->paused;
    else
        paused = 0;
    if (!paused) {
        state->time += D_00428304;
        {
            f32 start = state->result_duration - 60.0f;
            f32 time = state->time;
            s32 i;
            u8 *cursor;
            if (time >= start) {
                activate_panel_resources(assets);
                set_render_record_value((Node *)nodes->primary, 1, time - start);
                func_00258E20(state);
                update_render_animation_node((RenderRecordNode *)nodes->primary);
                i = 0;
                cursor = (u8 *)nodes;
                while (i < 2) {
                    node = ((Gen0 *)cursor)->f30;
                    if (((void *)node) != 0)
                        advance_render_animation_node((RenderRecordNode *)node, 1.0f);
                    ++i;
                    cursor += 4;
                }
            }
        }
        if (state->time < state->result_duration)
            return;
        state->phase = 1;
        state->time = 0.0f;
        set_task_callback(task, func_0025CE10);
        render_task = state->render_task;
        set_task_callback(render_task, func_0025C800);
        collect_render_node_graph((CollectRenderNode *)nodes->primary, 1);
        nodes->primary = 0;
        node = nodes->result;
        if (node)
            collect_render_node_graph((CollectRenderNode *)node, 1);
        nodes->result = 0;
        node = nodes->transition;
        if (node)
            collect_render_node_graph((CollectRenderNode *)node, 1);
        nodes->transition = 0;
        activate_panel_resources(assets);
        scale = find_character_animation_scale_key_index(state->characters[0]);
        nodes->primary = build_render_node_from_source(assets->resources->sources[0x5B + (scale & 1)], 0.0f);
        set_render_record_value((Node *)nodes->primary, 1, 0.0f);
        func_00258E20(state);
        update_render_animation_node((RenderRecordNode *)nodes->primary);
        node = nodes->side_nodes[0];
        if (node)
            collect_render_node_graph((CollectRenderNode *)node, 1);
        nodes->side_nodes[0] = 0;
        scale = find_character_animation_scale_key_index(state->characters[0]);
        bank = assets->resources;
        index = (scale & 1) + 0x28;
        nodes->side_nodes[0] = build_render_node_from_source(bank->sources[index], 0.0f);
        node = nodes->side_nodes[1];
        if (node)
            collect_render_node_graph((CollectRenderNode *)node, 1);
        nodes->side_nodes[1] = 0;
        scale = find_character_animation_scale_key_index(state->characters[1]);
        index = (scale & 1) + 0x2A;
        nodes->side_nodes[1] = build_render_node_from_source(assets->resources->sources[index], 0.0f);
    }
}
