#include "m2c_prelude.h"

typedef struct {
    f32 projection[2];
    f32 forward_offset;
    f32 projection_distance;
    f32 source[3];
} SceneCameraMode;

extern u8 *g_mode_reset_word_004284DC;
extern f32 D_0042803C;
extern f32 D_00427980;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern SceneCameraMode D_0040EB40[];

extern void func_002A4390(void *, f32);
extern void func_002C77F0(u8 *);
extern void set_render_source_vector(s32);
extern s32 push_vu_register_state(const void *);
extern void fill_default_view_projection_parameters(f32 *);
extern void func_001327B0(void *, s32, f32, f32);
extern void configure_view_projection_state(void *, f32, f32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern void set_vu_matrix_translation_xyz(f32, f32, f32);
extern s32 func_001347C0(s32);
extern void mask_and_set_render_feature_flags(s32, s32);
extern void func_002A4150(u8 *, f32);
extern void func_002C7560(void);
extern s32 pop_vu_register_states(u32);
extern void func_002C74F0(void);

void func_002C3220(void)
{
    const SceneCameraMode *camera;
    union {
        u128 align[6];
        f32 words[24];
    } projection;
    f32 source[4];
    func_002A4390(*((void **)(g_mode_reset_word_004284DC + 0x25C)), D_0042803C);
    func_002C77F0(g_mode_reset_word_004284DC);
    camera = &D_0040EB40[*((s32 *)(g_mode_reset_word_004284DC + 0x28C))];
    if (*((s32 *)(g_mode_reset_word_004284DC + 0x28C)) == 0xB && *((s32 *)(g_mode_reset_word_004284DC + 0x290)) == 3) {
        camera = &D_0040EB40[38];
    }
    {
        f32 x;
        f32 y;
        f32 z;
        z = camera->source[2];
        y = camera->source[1];
        x = camera->source[0];
        source[0] = x;
        source[3] = 1.0f;
        source[1] = y;
        source[2] = z;
    }
    set_render_source_vector((s32)source);
    D_00427980 = camera->projection_distance;
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    fill_default_view_projection_parameters(projection.words);
    func_001327B0(projection.words, 0, camera->projection[0], camera->projection[1]);
    configure_view_projection_state(projection.words, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    if (*((s32 *)(g_mode_reset_word_004284DC + 0x28C)) != 0x22 || *((s32 *)(g_mode_reset_word_004284DC + 0x294)) != 0) {
        set_vu_matrix_translation_xyz(0.0f, 0.0f, camera->forward_offset);
    } else {
        set_vu_matrix_translation_xyz(0.0f, 0.0f, -32.0f);
    }
    func_001347C0(0);
    mask_and_set_render_feature_flags(-1, 4);
    func_002A4150(*((void **)(g_mode_reset_word_004284DC + 0x25C)), 1.0f);
    func_002C7560();
    pop_vu_register_states(1);
    func_002C74F0();
}
