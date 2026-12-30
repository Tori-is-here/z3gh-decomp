#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef struct {
    u8 pad00[0x14];
    u8 *resource;
    u8 pad18[0x310];
    RenderRecordNode *node_at_328;
    RenderRecordNode *node_at_32c;
    u8 pad330[0x78];
    s32 mode;
    u8 pad3ac[0x70];
    s32 *selection;
    u8 pad420[8];
    s32 count;
} SceneState;

extern SceneState *D_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);

static inline void restore_color(RenderRecordNode *node, const f32 *color)
{
    if (color != 0) {
        const f32 *source = color;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(SceneState *state, RenderRecordNode *node, const f32 *position, const f32 *color)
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
    g_mode_render_context_reset_word_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_color(node, color);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

void func_002DCA80(void)
{
    SceneState *scene = D_00428500;
    if (scene->mode != 0)
        return;
    if (*scene->selection != scene->count - 1)
        render_node(scene, scene->node_at_32c, 0, 0);
    if (*scene->selection != 0) {
        RenderRecordNode *node = scene->node_at_328;
        render_node(D_00428500, node, 0, 0);
    }
}
