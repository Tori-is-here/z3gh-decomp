#include "m2c_prelude.h"
#include "vu_inline.h"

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
    u8 pad18[0x2C0];
    RenderRecordNode *node;
    u8 pad2dc[0x104];
    u8 vector_3e0[16];
    u8 vector_3f0[16];
    u8 pad400[0x40];
    s32 mode;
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
    g_mode_render_context_reset_word_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_position(node, restore);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

typedef struct { f32 x,y,z,w; } Vec;
extern void func_002DD890(Vec *, Vec *);
extern void func_002DDAF0(const u8 *, const u8 *);

void func_002DDC20(void)
{
    Vec c;
    Vec b;
    Vec a;
    SceneState *scene;
    RenderRecordNode *node;
    scene = D_00428500;
    {
        u8 *dst = (u8 *)(&c);
        const u8 *src = scene->vector_3e0;
        vu_copy(dst, (void *)src);
    }
    {
        u8 *dst = (u8 *)(&b);
        const u8 *src = scene->vector_3f0;
        vu_copy(dst, (void *)src);
    }
    func_002DD890(&a, &c);
    a.x = 0.0f;
    a.w = 1.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    b.w = c.w;
    node = scene->node;
    render_node(D_00428500, node, &a.x, (const u8 *)(&c));
    if (scene->mode == 0)
        func_002DDAF0((const u8 *)(&c), (const u8 *)(&b));
    else
        func_002DDAF0((const u8 *)(&b), (const u8 *)(&c));
}
