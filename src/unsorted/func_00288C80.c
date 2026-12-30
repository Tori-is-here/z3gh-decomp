#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct tcb_record MenuTask;
typedef void (*MenuCallback)(MenuTask *);
typedef struct ViewTransformRecord { f32 source[4],operand[4],orientation[4],angle,fov;u32 flags,last; } ViewTransformRecord;
typedef struct ProjectionScaleOutput { u8 pad[0x3c];f32 vertical_scale; } ProjectionScaleOutput;
typedef union {f32 parameters[24];ProjectionScaleOutput scale;} CameraProjectionParameters;
extern s32 func_00145040(s32,s32,s32,s32 *);
extern s32 func_00145200(s32,s32,f32);
extern void func_0020B650(void *);
extern void func_0020C4E0(s32);
extern void build_and_dispatch_render_records_from_source_graph(void *,s32,f32);
extern void compute_projection_scale_and_apply_view(ProjectionScaleOutput *,ViewTransformRecord *,f32);
extern void configure_view_projection_state(void *,f32,f32);
extern void dispatch_descriptor_record_phase_callbacks(void *);
extern void fill_default_view_projection_parameters(f32 *);
extern void initialize_identity_matrix(void *);
extern void initialize_view_transform_parameters(u32 *);
extern s32 pop_vu_register_states(u32);
extern void prepare_and_render_timeline_record(const void *,f32);
extern s32 push_vu_register_state(const void *);
extern s32 query_render_animation_mask(void *,f32);
extern void queue_zbuf_register_update(s32,s32);
extern void retire_tcb_record(MenuTask *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void set_record_word_0x38_to_minus_one(void *);
extern void set_resource_translation_context(const void *,u32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern s32 update_render_state_token_pair(s32,u32);
extern u32 D_00427EB8,D_004282FC,D_00428300;
extern const void *D_004282F8;
extern f32 D_0042803C,D_004960D0[];
extern u8 *g_mode_reset_word_004283C0;
extern void func_00288820(MenuTask *);
#define I(p,o) (*(s32 *)((p)+(o)))
#define P(p,o) (*(u8 **)((p)+(o)))
void func_00288C80(MenuTask *task)
{
    ViewTransformRecord view;
    CameraProjectionParameters projection;
    u8 *resources;
    u8 *track;
    s32 prior;
    s32 graph;
    s32 anim;
    u32 translation;
    const void *resource;
    if (I(g_mode_reset_word_004283C0, 0x48) < 2)
        return;
    if (I(g_mode_reset_word_004283C0, 0x48) == 2)
        I(g_mode_reset_word_004283C0, 0x48) = 3;
    if (I(g_mode_reset_word_004283C0, 0x48) == 8) {
        set_record_word_0x38_to_minus_one(P(g_mode_reset_word_004283C0, 0x44));
        P(g_mode_reset_word_004283C0, 0x44) = 0;
        retire_tcb_record(task);
        return;
    }
    resources = P(g_mode_reset_word_004283C0, 0x30);
    track = g_mode_reset_word_004283C0 + 0xc4;
    queue_zbuf_register_update(0, 1);
    prior = update_render_state_token_pair(0, 0x30000);
    graph = 1;
    anim = 0x16;
    if (I(g_mode_reset_word_004283C0, 0x48) == 7) {
        graph = 2;
        anim = 0x1b;
    }
    translation = I(g_mode_reset_word_004283C0, 0x54) + 0x500;
    resource = P(g_mode_reset_word_004283C0, 0x34);
    D_004282F8 = resource;
    D_00428300 = translation;
    D_004282FC = 0;
    set_resource_translation_context(resource, translation);
    D_00427EB8 = 0;
    prepare_and_render_timeline_record(P(P(resources, 0x1c), anim * 4), I(track, 8) * D_0042803C);
    if (query_render_animation_mask(P(P(resources, 0x1c), 0x5c), I(track, 8) * D_0042803C) == 0xff) {
        if (!(*((s16 *)(g_mode_reset_word_004283C0 + 0x62)) & 2)) {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 1, 0);
            *((s16 *)(g_mode_reset_word_004283C0 + 0x62)) |= 2;
        }
        initialize_identity_matrix(0);
        initialize_view_transform_parameters((u32 *)(&view));
        fill_default_view_projection_parameters(projection.parameters);
        configure_view_projection_state(&projection, 0.0f, 0.0f);
        save_vu_matrix_and_load_optional(0);
        compute_projection_scale_and_apply_view(&projection.scale, &view, 480.0f);
        func_0020C4E0(0);
        transform_four_vectors_with_two_global_matrices(0);
        vu_restore_transform();
        push_vu_register_state(0);
        initialize_identity_matrix(0);
        func_0020B650(P(g_mode_reset_word_004283C0, 0x44));
        dispatch_descriptor_record_phase_callbacks(P(g_mode_reset_word_004283C0, 0x44));
        pop_vu_register_states(1);
    }
    build_and_dispatch_render_records_from_source_graph(P(P(resources, 0x14), graph * 4), 1,
                                                        I(track, 8) * D_0042803C);
    I(track, 8)++;
    if (query_render_animation_mask(P(P(resources, 0x1c), 0x60), I(track, 8) * D_0042803C) == 0xff) {
        u8 *parent = P(g_mode_reset_word_004283C0, 0x28);
        *((MenuCallback *)(parent + 0x1c)) = (func_00288820 == 0) ? (0) : (func_00288820);
    }
    update_render_state_token_pair(0, prior);
    queue_zbuf_register_update(0, 0);
}
