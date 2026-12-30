#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef struct SceneState {
    u8 pad00[0xC];
    unsigned char grown_C[0x8];
    u8 *resource;
    u8 pad10[0x30];
    RenderRecordNode *node_at_38;
    u8 pad3c[0x14];
    unsigned char grown_58[0x8];
    RenderRecordNode *node_at_58;
    RenderRecordNode *node_at_5c;
    RenderRecordNode *node_at_60;
    RenderRecordNode *node_at_64;
} SceneState;

extern SceneState *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(RenderRecordNode *);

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

static inline void render_node(RenderRecordNode *node, const f32 *position, const u8 *restore)
{
    SceneState *state = g_mode_reset_word_00428500;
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
    collect_render_queue_records(node);
    pop_render_state_record();
}

void func_002E2B20(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    render_node(scene->node_at_38, 0, 0);
    render_node(scene->node_at_58, 0, 0);
    render_node(scene->node_at_5c, 0, 0);
    render_node(scene->node_at_60, 0, 0);
    render_node(scene->node_at_64, 0, 0);
}
