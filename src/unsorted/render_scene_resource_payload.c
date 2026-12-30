#include "m2c_prelude.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Viewport { s8 a, b, c, d; s16 width, height, right, bottom; u32 first, second; } Viewport;
typedef struct Payload { u8 matrix[0x40]; u8 context[0xB0]; void *object, *components; u32 packet; } Payload;
extern void func_00130E20(Viewport *, s32);
extern void fill_default_view_projection_parameters(f32 *);
extern void func_001330C0(f32 *, f32, f32);
extern void queue_gs_scissor_rect(f32 *, u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void func_00138610(void *);
extern void flush_render_packet_batch(void);
extern void prepare_dual_context_records(s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void *get_render_source_vector(void);
extern void process_transform_matrix_context(void *, void *, void *, s32);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void process_resource_transform_object(void *);
extern void draw_character_component_set(void *);
extern u32 func_001312E0(u32, u32, u32, void *);
extern void configure_view_projection_state(void *, f32, f32);
extern u32 D_0042795C, D_00428224;
extern void *D_00428228, *D_00428230;
extern f32 D_00427944;
extern s32 g_mode_render_context_reset_word_00427EB8;
static inline void clear_target(void)
{
    Vector corner = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 color[4] = {0};
    func_00137930(0x100, color, -1, 0, 0);
    func_00138610(&corner);
    corner.y = 256.0f;
    corner.x = 256.0f;
    func_00138610(&corner);
    flush_render_packet_batch();
}
static inline void limit_target(void)
{
    Vector scissor = {1.0f, 1.0f, 255.0f, 255.0f};
    queue_gs_scissor_rect(&scissor.x, 1);
}
void render_scene_resource_payload(Payload *payload)
{
    Viewport viewport = {0, 0, 1, 1, 256, 256, 256, 256};
    f32 view[24];
    s32 saved;
    viewport.second = viewport.first = D_0042795C >> 5;
    func_00130E20(&viewport, 0);
    fill_default_view_projection_parameters(view);
    func_001330C0(view, 0.0f, 0.0f);
    queue_gs_scissor_rect(0, 0);
    saved = update_render_state_token_pair(0, 0x20002);
    clear_target();
    limit_target();
    prepare_dual_context_records(0);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_vu_register_state(payload);
    {
        void *source = get_render_source_vector();
        D_00427944 = 4.0f;
        process_transform_matrix_context(payload->context, source, payload->object, 0);
    }
    D_00427944 = 0.0f;
    transform_four_vectors_with_two_global_matrices(payload->context);
    update_render_state_words(0x13C00728, 0, 0, 0x10800200, 0);
    set_global_float_quad(0.0f, 0.0f, 0.0f, 1.0f);
    process_resource_transform_object(payload->object);
    draw_character_component_set(payload->components);
    update_render_state_words(0, 0x13C00728, 0, 0, 0);
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    pop_vu_register_states(1);
    update_render_state_token_pair(0, saved);
    payload->packet = func_001312E0(0, D_00428224, 0, 0);
    func_00130E20(0, 0);
    configure_view_projection_state(D_00428228, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(D_00428230);
    queue_gs_scissor_rect(0, 0);
}
