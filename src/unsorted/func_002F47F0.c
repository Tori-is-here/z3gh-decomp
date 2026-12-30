#include "m2c_prelude.h"

typedef struct {
    f32 x, y, z, w;
} QuadVector;
typedef struct {
    u8 reserved00[0x20];
    f32 x, y;
} AnimationPosition;
typedef struct RenderRecordNode {
    u8 reserved00[0x30];
    AnimationPosition *position;
} RenderRecordNode;
typedef struct {
    u8 reserved00[0x10];
    s16 width, height;
} SceneTexture;
typedef struct {
    u8 reserved00[4];
    RenderRecordNode *backdrop;
    RenderRecordNode *overlay;
    s32 phase;
    u8 reserved10[0x38];
    s32 texture_index;
    SceneTexture *texture;
    u8 reserved50[4];
    u8 *overlay_base;
    u8 *texture_base;
} SceneState;

extern SceneState *D_00428538;
extern s32 D_00427EB8, D_004282FC, D_00428300;
extern u8 *D_004282F8;
extern void set_resource_translation_context(u8 *, s32);
extern void func_00137930(u32, const void *, s32, u64, u64);
extern void append_vu_render_record(const void *, const void *);
extern void flush_render_packet_batch(void);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_and_render_records_for_node(u8 *);

void func_002F47F0(void)
{
    SceneState *state = D_00428538;
    if (!state->backdrop) {
        return;
    }
    if (state->phase == 1) {
        QuadVector point_last __attribute__((aligned(16)));
        QuadVector point_first __attribute__((aligned(16)));
        QuadVector uv_last __attribute__((aligned(16)));
        QuadVector uv_first __attribute__((aligned(16)));
        u8 *header;
        AnimationPosition *position;
        SceneTexture *texture;
        u32 last_uv;
        u32 last_y;
        position = state->backdrop->position;
        texture = state->texture;
        set_resource_translation_context(state->texture_base, 0x05100000);
        last_y = (u32)(&point_last.y);
        last_uv = (u32)(&uv_last);
        point_first.x = position->x - 0.5f * texture->width;
        point_first.y = position->y - 0.5f * texture->height;
        point_first.z = 0.0f;
        point_first.w = 1.0f;
        *((f32 *)((u32)((u32)(&point_last.x)))) = position->x + 0.5f * texture->width;
        *((f32 *)last_y) = position->y + 0.5f * texture->height;
        point_last.z = 0.0f;
        point_last.w = 1.0f;
        uv_first.x = 0.0f;
        uv_first.y = 0.0f;
        uv_first.z = 1.0f;
        uv_first.w = 1.0f;
        *((f32 *)last_uv) = texture->width - 0.5f;
        uv_last.y = texture->height - 0.5f;
        uv_last.z = 1.0f;
        uv_last.w = 1.0f;
        func_00137930(0x40000c24, 0, state->texture_index, 0x44, 5);
        append_vu_render_record(&point_first, &uv_first);
        append_vu_render_record((QuadVector *)((u32)((u32)(&point_last.x))), (QuadVector *)last_uv);
        flush_render_packet_batch();
        header = state->overlay_base;
        D_004282F8 = header;
        D_00428300 = 0x05000000;
        D_004282FC = 0;
        set_resource_translation_context(header, 0x05000000);
        D_00427EB8 = 0;
        advance_render_animation_node(state->overlay, 1.0f);
        state->overlay->position->x += 0.5f * (point_first.x + *((f32 *)((u32)((u32)(&point_last.x)))));
        state->overlay->position->y += *((f32 *)last_y);
        collect_and_render_records_for_node((u8 *)state->overlay);
    } else {
        return;
    }
}
