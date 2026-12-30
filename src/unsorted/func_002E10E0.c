#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef void (*SceneCallback)(void);
typedef struct SceneState {
    u8 pad00[0x14];
    u8 *resource;
    u8 pad18[0x68];
    RenderRecordNode *node_at_80;
    u8 pad84[0x2EC];
    SceneCallback scene_callback;
    u8 pad374[0x18];
    SceneCallback draw_callback;
    u8 pad390[0x18];
    s32 selection;
    u8 pad3ac[0x34];
    u8 vector_3e0[16];
    u8 vector_3f0[16];
} SceneState;

extern SceneState *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);

static inline void restore_position(RenderRecordNode *node, const u8 *restore)
{
    if (restore != 0) {
        const u8 *source = restore;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(SceneState *state, RenderRecordNode *node, const f32 *position, const u8 *restore)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    resource = state->resource;
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = 0;
    set_resource_translation_context(resource, 0);
    D_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_position(node, restore);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

extern void func_002E6D60(void);
extern void func_002E7FA0(void);
extern void func_002E71D0(void);
extern void func_002E0CC0(void);
extern void func_002E0D80(const u8 *first, const u8 *second, const u8 *third, const u8 *fourth);

void func_002E10E0(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    SceneCallback callback = scene->scene_callback;
    if (callback == func_002E6D60 || callback == 0 || callback == func_002E71D0 || callback == func_002E7FA0) {
        RenderRecordNode *node = scene->node_at_80;
        render_node(g_mode_reset_word_00428500, node, 0, scene->vector_3f0);
    } else {
        render_node(scene, scene->node_at_80, 0, scene->vector_3e0);
    }
    if (scene->draw_callback == func_002E0CC0) {
        switch (scene->selection) {
        case 0:
            func_002E0D80(scene->vector_3e0, scene->vector_3f0, scene->vector_3f0, scene->vector_3f0);
            break;

        case 1:
            func_002E0D80(scene->vector_3f0, scene->vector_3e0, scene->vector_3f0, scene->vector_3f0);
            break;

        case 2:
            func_002E0D80(scene->vector_3f0, scene->vector_3f0, scene->vector_3e0, scene->vector_3f0);
            break;

        default:
            func_002E0D80(scene->vector_3f0, scene->vector_3f0, scene->vector_3f0, scene->vector_3e0);
            break;
        }

    } else {
        const u8 *all = scene->vector_3f0;
        func_002E0D80(all, all, all, all);
    }
}
