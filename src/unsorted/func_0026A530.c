#include "m2c_prelude.h"
#include "vu_matrix_state.h"
typedef struct RenderRecordNode RenderRecordNode;

typedef struct PanelRenderOwner {
    void *bank;
    u8 *resource;
    u8 pad08[4];
    u8 *view_resource;
    RenderRecordNode *background;
    RenderRecordNode *panels[12];
    RenderRecordNode *pair44[2];
    RenderRecordNode *pair4C[2];
    RenderRecordNode *lead, *overlay, *items[7], *marker, *footer;
    RenderRecordNode *pair80[2];
    RenderRecordNode *caption;
    void *transform;
} PanelRenderOwner;

extern void func_0012FD00(void);
extern void func_002698C0(PanelRenderOwner *);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void begin_render_packet_frame(void);
extern void collect_render_queue_records(u8 *);
extern void configure_view_projection_state(void *, f32, f32);
extern void flush_render_queue_records(void);
extern void process_transform_matrix_descriptor(void *);
extern void set_resource_translation_context(u8 *, s32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern u8 g_mode_vu_render_state_context_003A7000[], D_004346C0[];
extern f32 D_00427C14, D_00427C18, D_00427C1C, D_00427C20, D_00427C24;
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282FC, D_00428300;
extern u8 *D_004282F8;
extern f32 D_0044AAF8[];

static inline void queue_node(RenderRecordNode *node)
{
    if (node) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
}

void func_0026A530(PanelRenderOwner *owner)
{
    f32 time;
    f32 scale;
    f32 one = 1.0f;
    u8 *resource;
    RenderRecordNode *first;
    RenderRecordNode *second;
    begin_render_packet_frame();
    D_0044AAF8[0] += D_00427C24;
    if (D_0044AAF8[0] > 1.0f) {
        D_0044AAF8[0] -= 1.0f;
    } else if (D_0044AAF8[0] < 0.0f) {
        D_0044AAF8[0] += 1.0f;
    }
    set_resource_translation_context(owner->view_resource, 0x2000);
    configure_view_projection_state(D_004346C0, 400.0f, 400.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    compose_vu_translation_from_three_axes(D_00427C14, D_00427C18, D_00427C1C);
    scale = D_00427C20;
    scale_active_vu_matrix_xyz_from_scalars(scale, scale, scale);
    process_transform_matrix_descriptor(owner->transform);
    pop_vu_register_states(1);
    resource = owner->resource;
    D_004282F8 = resource;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x1000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    {
        RenderRecordNode *panel = owner->background;
        s32 i;
        queue_node(panel);
        for (i = 0; i < 12; i++) {
            panel = owner->panels[i];
            queue_node(panel);
        }
    }
    first = owner->pair80[0];
    second = owner->pair80[1];
    queue_node(first);
    queue_node(second);
    first = owner->pair44[0];
    second = owner->pair44[1];
    queue_node(first);
    queue_node(second);
    first = owner->pair4C[0];
    second = owner->pair4C[1];
    queue_node(first);
    queue_node(second);
    func_002698C0(owner);
    flush_render_queue_records();
    func_0012FD00();
}
