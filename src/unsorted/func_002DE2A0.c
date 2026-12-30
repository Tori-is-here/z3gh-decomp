#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef struct SceneState {
    u8 pad00[0xC];
    unsigned char grown_C[0x8];
    u8 *resource;
    u8 pad10[0x29C];
    unsigned char grown_2AC[0x8];
    RenderRecordNode *node_2ac;
    RenderRecordNode *node_2b0;
    RenderRecordNode *node_2b4;
    RenderRecordNode *node_2b8;
    RenderRecordNode *node_2bc;
    RenderRecordNode *node_2c0;
    RenderRecordNode *node_2c4;
} SceneState;

extern u16 D_0058664C[], D_00586704[];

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

typedef struct SceneVector {
    f32 x, y, z, w;
} SceneVector;

typedef struct SceneDisplaySettings {
    u8 pad00[0x1C];
    s16 index;
    u8 pad1e[6];
    s32 x, y;
} SceneDisplaySettings;

extern u8 D_00496098[];

void func_002DE2A0(void)
{
    union {
        SceneVector xyz;
        u128 alignment;
    } position;
    SceneDisplaySettings *display = (SceneDisplaySettings *)D_00496098;
    SceneState *scene = g_mode_reset_word_00428500;
    RenderRecordNode *node;
    u32 flags;
    flags = D_0058664C[0] | D_00586704[0];
    position.xyz.x = display->x;
    position.xyz.y = display->y;
    position.xyz.w = 1.0f;
    position.xyz.z = 0.0f;
    if (flags & 0x2000) {
        render_node(scene, scene->node_2b0, &position.xyz.x, 0);
        return;
    }
    if (flags & 0x8000) {
        render_node(scene, scene->node_2b4, 0, 0);
        node = scene->node_2ac;
        render_node(g_mode_reset_word_00428500, node, 0, 0);
        return;
    }
    render_node(scene, scene->node_2ac, 0, 0);
    {
        RenderRecordNode *current_node = scene->node_2b8;
        render_node(g_mode_reset_word_00428500, current_node, 0, 0);
    }
    {
        RenderRecordNode *current_node = scene->node_2bc;
        render_node(g_mode_reset_word_00428500, current_node, 0, 0);
    }
    {
        RenderRecordNode *current_node = scene->node_2c0;
        render_node(g_mode_reset_word_00428500, current_node, &position.xyz.x, 0);
    }
    {
        RenderRecordNode *current_node = scene->node_2c4;
        render_node(g_mode_reset_word_00428500, current_node, &position.xyz.x, 0);
    }
}
