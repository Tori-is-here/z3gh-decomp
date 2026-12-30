#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { unsigned __int128 a, b; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
extern RenderStateRecord *D_004282C0;
extern u32 D_004282C8;

typedef struct AnimationContext {
    u8 pad[0x10];
    void *secondary;
} AnimationContext;
typedef struct RenderRecordNode {
    AnimationContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
} RenderRecordNode;

extern f32 D_00428304;
extern void set_render_record_value(RenderRecordNode *, f32, u32);
extern void update_render_animation_node(RenderRecordNode *);
extern s32 query_render_animation_mask(void *, f32);

void advance_render_animation_node(RenderRecordNode *node, f32 delta)
{
    RenderStateRecord *current;
    f32 frame;
    s32 mask;
    if ((node->flags & 1u) == 0)
        return;
    frame = node->frame + D_00428304 * delta;
    if (frame < 0.0f)
        frame = 0.0f;
    set_render_record_value(node, frame, 1);
    current = D_004282C0;
    D_004282C0 = current + 1;
    current[1].a = current->a;
    current[1].pair = current->pair;
    current[1].d = current->d;
    current[1].e = current->e;
    ++D_004282C8;
    update_render_animation_node(node);
    --D_004282C8;
    --D_004282C0;
    if (node->modes & 1u)
        mask = query_render_animation_mask(node->context, node->frame);
    else if (node->modes & 2u)
        mask = query_render_animation_mask(node->context->secondary, node->frame);
    else
        mask = -1;
    node->mask = mask;
}
