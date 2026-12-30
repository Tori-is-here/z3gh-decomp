#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;

#include "render_record_queue.h"
#include "vu_inline.h"

typedef struct {
    u8 pad00[0xC];
    unsigned char grown_C[0x8];
    u8 *resource;
    u8 pad10[8]; u8 *nodes[6];
    RenderRecordNode *marker;
    u8 pad34[0x344];
    unsigned char grown_378[0x24];
    s32 selection;
} SceneState;

extern SceneState *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);

static inline void restore_color(RenderRecordNode *node, const f32 *color)
{
    if (color != 0) {
        const f32 *source = color;
        u8 *destination = (u8 *)node->record_30 + 0x50;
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
    D_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

void func_002E1CC0(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    f32 position[4];
    RenderRecordNode *node;
    vu_clear(position);
    position[1] = *((f32 *)(*((u8 **)(scene->nodes[scene->selection] + 0x30)) + 0x24)) - 140.0f;
    node = *((RenderRecordNode **)(((u8 *)scene) + 0x3C));
    render_node(g_mode_reset_word_00428500, node, position, 0);
}
