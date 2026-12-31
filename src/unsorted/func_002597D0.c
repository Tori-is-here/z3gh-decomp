#include "m2c_prelude.h"
#include "results_panel_task.h"
#include "task_callback.h"

typedef struct Contest {
    s32 unknown_00;
    s32 mode;
    u8 unknown_08[0x14];
    u16 left;
    u16 right;
} Contest;

typedef struct ContestTask {
    u8 unknown_00[0x30];
    Contest contest;
} ContestTask;

extern ContestTask *D_00543284[];
extern s32 func_0021EA90(s32);
extern void func_002591E0(PanelRenderTask *);

static inline s32 is_paused(void)
{
    return D_00428160 != 0 ? D_00428160->paused : 0;
}

static inline s32 get_contest_result(void)
{
    ContestTask *task = D_00543284[0];
    Contest *contest;

    if (task == 0)
        return -2;
    contest = &task->contest;
    if (contest->mode == 1)
        return -1;
    if (contest->right == 0)
        return 1;
    if (contest->left == contest->right || contest->left == 0)
        return 0;
    return 1;
}

static inline void remove_node(RenderNode **node)
{
    if (*node != 0)
        collect_render_node_graph((CollectRenderNode *)*node, 1);
    *node = 0;
}

static inline RenderNode *build_node(PanelAssets *assets, s32 index)
{
    return build_render_node_from_source(assets->resources->sources[index], 0.0f);
}

/* Runs the round results panel between two rounds: shows, holds and clears the result. */
void func_002597D0(PanelTask *task)
{
    PanelState *state = &task->state;
    PanelNodes *nodes = &state->render_task->nodes;
    PanelAssets *assets = D_00427A04;
    s32 i;
    s32 side;
    s32 key;
    s32 number;
    f32 value;
    f32 frame;

    if (is_paused())
        return;
    activate_panel_resources(assets);
    switch (state->phase) {
    case 4:
        state->time += D_00428304;
        if (state->exit_duration - state->time <= 20.0f) {
            set_render_record_value((Node *)nodes->primary, 1, 20.0f - (state->exit_duration - state->time));
            func_00258E20(state);
            update_render_animation_node((RenderRecordNode *)nodes->primary);
        }
        if (state->time >= state->exit_duration) {
            state->phase = 1;
            state->time = 0.0f;
            state->round_slot++;
            set_task_callback(task, func_0025A3D0);
            set_task_callback(state->render_task, func_002593A0);
            remove_node(&nodes->primary);
            remove_node(&nodes->result);
            remove_node(&nodes->transition);
            activate_panel_resources(assets);
            key = find_character_animation_scale_key_index(state->characters[0]);
            nodes->primary = build_node(assets, (key & 1) + 0x26);
            set_render_record_value((Node *)nodes->primary, 1, 0.0f);
            func_00258E20(state);
            update_render_animation_node((RenderRecordNode *)nodes->primary);
            remove_node(&nodes->side_nodes[0]);
            number = find_character_animation_scale_key_index(state->characters[0]);
            number = (number & 1) + 0x28;
            nodes->side_nodes[0] = build_node(assets, number);
            remove_node(&nodes->side_nodes[1]);
            number = find_character_animation_scale_key_index(state->characters[1]) & 1;
            number += 0x2A;
            nodes->side_nodes[1] = build_node(assets, number);
        }
    case 3:
        for (i = 0; i < 2; i++) {
            find_character_animation_scale_key_index(state->characters[i]);
            switch (state->round_flags[i][state->round_slot]) {
            case 1:
                value = 1.0f;
                break;
            case 2:
                value = 2.0f;
                break;
            case 4:
                value = 4.0f;
                break;
            case 8:
                value = 3.0f;
                break;
            default:
                value = 0.0f;
                break;
            }
            if (state->round_slot <= 1 && nodes->round_markers[i][state->round_slot] != 0) {
                set_render_record_value((Node *)nodes->round_markers[i][state->round_slot], 0,
                                        nodes->round_markers[i][state->round_slot]->frame + D_00428304);
                set_render_record_value((Node *)nodes->round_markers[i][state->round_slot]->child, 0,
                                        value - 1.0f);
                update_render_animation_node((RenderRecordNode *)nodes->round_markers[i][state->round_slot]);
            }
        }
        break;
    case 5:
        state->time += D_00428304;
        advance_render_animation_node((RenderRecordNode *)nodes->side_nodes[0], 1.0f);
        advance_render_animation_node((RenderRecordNode *)nodes->side_nodes[1], 1.0f);
        if (state->time < state->result_duration)
            return;
        state->phase = 2;
        state->time = 0.0f;
        set_task_callback(task, func_0025A020);
        set_task_callback(state->render_task, func_002591E0);
        for (side = 0; side < 2; side++) {
            collect_render_node_graph((CollectRenderNode *)nodes->side_nodes[side], 1);
            nodes->side_nodes[side] = 0;
        }
        collect_render_node_graph((CollectRenderNode *)nodes->primary, 1);
        nodes->primary = 0;
        key = find_character_animation_scale_key_index(state->characters[0]);
        if (get_contest_result() == 1) {
            func_001EA470(1, 0x2F, 0, 0, 0.0f, 1.0f);
            number = find_character_animation_scale_key_index(state->characters[0]);
            nodes->primary = build_node(assets, (number & 1) + 0x32);
            set_render_record_value((Node *)nodes->primary, 1, 0.0f);
            func_00258E20(state);
            update_render_animation_node((RenderRecordNode *)nodes->primary);
            number = func_0021EA90(state->characters[0]);
            if (number == -1)
                number = 2;
            number += key * 3 + 0x45;
            nodes->result = build_node(assets, number);
        } else {
            func_001EA470(1, 0x30, 0, 0, 0.0f, 1.0f);
            state->alternate_result = 1;
            number = find_character_animation_scale_key_index(state->characters[1]);
            nodes->primary = build_node(assets, (number & 1) + 0x34);
            set_render_record_value((Node *)nodes->primary, 1, 0.0f);
            func_00258E20(state);
            update_render_animation_node((RenderRecordNode *)nodes->primary);
            number = func_0021EA90(state->characters[1]);
            if (number == -1)
                number = 2;
            number += key * 3 + 0x4B;
            nodes->result = build_node(assets, number);
        }
        switch (state->round_flags[0][state->round_slot]) {
        case 1:
            collect_render_node_graph((CollectRenderNode *)nodes->selector_1, 1);
            nodes->selector_1 = 0;
            break;
        case 2:
            collect_render_node_graph((CollectRenderNode *)nodes->selector_2, 1);
            nodes->selector_2 = 0;
            break;
        case 4:
            collect_render_node_graph((CollectRenderNode *)nodes->selector_4, 1);
            nodes->selector_4 = 0;
            break;
        case 8:
            collect_render_node_graph((CollectRenderNode *)nodes->selector_8, 1);
            nodes->selector_8 = 0;
            break;
        }
        if (state->round_slot <= 1) {
            key = find_character_animation_scale_key_index(state->characters[0]);
            if (state->round_flags[0][state->round_slot] != 0) {
                if (state->round_slot == 1 && nodes->round_markers[0][0] != 0) {
                    frame = nodes->round_markers[0][0]->child->frame;
                    collect_render_node_graph((CollectRenderNode *)nodes->round_markers[0][0], 1);
                    nodes->round_markers[0][0] = 0;
                    nodes->round_markers[0][0] = build_node(assets, (key & 1) * 2 + 0x52);
                    set_render_record_value((Node *)nodes->round_markers[0][0], 0, 100.0f);
                    set_render_record_value((Node *)nodes->round_markers[0][0]->child, 0, frame);
                    update_render_animation_node((RenderRecordNode *)nodes->round_markers[0][0]);
                }
                nodes->round_markers[0][state->round_slot] = build_node(assets, (key & 1) * 2 + 0x51);
            }
            key = find_character_animation_scale_key_index(state->characters[1]);
            if (state->round_flags[1][state->round_slot] != 0) {
                nodes->round_markers[1][state->round_slot] =
                    build_node(assets, state->round_slot + ((key & 1) * 2 + 0x55));
            }
        }
        break;
    }
}
