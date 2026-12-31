#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;

typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef struct SceneState {
    u8 unknown_000[0x14];
    u8 *resource;
    u8 unknown_018[0x29C];
    RenderRecordNode *background;
    RenderRecordNode *progress;
    u8 unknown_2BC[0x18C];
    s16 position;
} SceneState;

extern SceneState *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern void func_002DD890(f32 *, f32 *);
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);

static inline void render_node(RenderRecordNode *node, const f32 *position, const u8 *restore)
{
    u8 *record;
    u8 *resource;
    SceneState *state = g_mode_reset_word_00428500;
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
    record = (u8 *)node;
    pop_render_state_record();
    if (restore) {
        const u8 *source = restore;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        asm {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
    collect_render_queue_records(record);
    pop_render_state_record();
}

static inline void set_marker_height(f32 *position, SceneState *scene)
{
    u32 row = scene->position;
    row = row; /* needed to match */
    position[1] = 185.0f - (((f32)(128 - ((s16)row))) * 1.77f);
}

void func_002DE650(void)
{
    f32 *vector;
    f32 position[4];
    f32 restore[4];
    SceneState *scene = g_mode_reset_word_00428500;
    func_002DD890(position, restore);
    render_node(scene->background, position, (const u8 *)restore);
    vector = position;
    asm volatile {
        sqc2 vf0, 0(vector)
    }
    set_marker_height(position, scene);
    render_node(scene->progress, position, (const u8 *)restore);
}
