#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef void (*SceneCallback)(void);
typedef struct SceneState {
    u8 pad00[0xC];
    unsigned char grown_C[0x8];
    u8 *resource;
    u8 pad10[0x90];
    unsigned char grown_9C[0x4];
    RenderRecordNode *node_at_9c;
    u8 pad_a0[0x2A8];
    unsigned char grown_344[0x18];
    SceneCallback scene_callback;
    u8 pad348[0x18];
    SceneCallback draw_callback;
    u8 pad364[0x18];
    s32 selection;
    u8 pad380[0x34];
    u8 vector_3b0[16];
    u8 vector_3c0[16];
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
extern void func_002E0780(void);
extern void func_002E0840(const u8 *left, const u8 *right);

void func_002E0970(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    SceneCallback callback = scene->scene_callback;
    if (callback == func_002E6D60 || callback == 0 || callback == func_002E7FA0) {
        RenderRecordNode *node = scene->node_at_9c;
        render_node(g_mode_reset_word_00428500, node, 0, scene->vector_3c0);
    } else {
        render_node(scene, scene->node_at_9c, 0, scene->vector_3b0);
    }
    if (scene->draw_callback == func_002E0780) {
        if (scene->selection == 0)
            func_002E0840(scene->vector_3b0, scene->vector_3c0);
        else
            func_002E0840(scene->vector_3c0, scene->vector_3b0);
    } else {
        const u8 *both = scene->vector_3c0;
        func_002E0840(both, both);
    }
}
