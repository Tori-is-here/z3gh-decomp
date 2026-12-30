#include "m2c_prelude.h"
extern void collect_render_queue_records(u8 *node);
extern void pop_render_state_record(void);
typedef struct RenderStateRecord RenderStateRecord;
extern void push_render_state_record(const RenderStateRecord *record);
extern void set_resource_translation_context(u8 *resource, s32 limit);
extern s32 D_00427EB8;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
typedef struct AnimationContext AnimationContext;
typedef struct SceneQueuedRecord {
    u8 unknown_00[0x50];
    f32 position[4];
} SceneQueuedRecord;
typedef struct RenderRecordNode {
    AnimationContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
    u8 unknown_14[0x14];
    struct RenderRecordNode *link_28;
    struct RenderRecordNode *link_2C;
    SceneQueuedRecord *queued;
} RenderRecordNode;
extern void advance_render_animation_node(RenderRecordNode *node, f32 delta);
typedef struct {
    u8 unknown_00[0xC];
    unsigned char grown_C[0x8];
    u8 *resource_context;
    u8 unknown_10[0x64];
    unsigned char grown_74[0x8];
    RenderRecordNode *primary[4];
    RenderRecordNode *alternate[3];
} SceneRenderOwner;
extern SceneRenderOwner *g_mode_reset_word_00428500;
extern void apply_render_position_vector(const f32 *vector);
static inline void begin_scene_record(const f32 *position, SceneRenderOwner *owner, RenderRecordNode *node, const f32 *vector)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    resource = owner->resource_context;
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = 0;
    set_resource_translation_context(resource, 0);
    D_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (vector != 0) {
        u8 *position_destination = (u8 *)node->queued->position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vector)
            sqc2 vf1, 0(position_destination)
        }
    }
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}
void func_002E0D80(const u8 *first, const u8 *second, const u8 *third, const u8 *fourth)
{
    void *active;
    active = g_mode_reset_word_00428500;
    {
        RenderRecordNode *pair_node = ((SceneRenderOwner *)active)->primary[0];
        begin_scene_record(0, active, pair_node, (const f32 *)first);
        pair_node = ((SceneRenderOwner *)active)->alternate[0];
        begin_scene_record(0, g_mode_reset_word_00428500, pair_node, (const f32 *)first);
    }
    do {
        RenderRecordNode *pair_node = ((SceneRenderOwner *)active)->primary[1];
        begin_scene_record(0, g_mode_reset_word_00428500, pair_node, (const f32 *)second);
        pair_node = ((SceneRenderOwner *)active)->alternate[1];
        begin_scene_record(0, g_mode_reset_word_00428500, pair_node, (const f32 *)second);
    } while (0);
    do {
        RenderRecordNode *pair_node = ((SceneRenderOwner *)active)->primary[2];
        begin_scene_record(0, g_mode_reset_word_00428500, pair_node, (const f32 *)third);
        pair_node = ((SceneRenderOwner *)active)->alternate[2];
        begin_scene_record(0, g_mode_reset_word_00428500, pair_node, (const f32 *)third);
    } while (0);
    active = ((SceneRenderOwner *)active)->primary[3];
    begin_scene_record(0, g_mode_reset_word_00428500, active, (const f32 *)fourth);
}
