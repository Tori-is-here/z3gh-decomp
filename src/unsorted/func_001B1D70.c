#include "m2c_prelude.h"

void initialize_identity_matrix(s32);
void func_001AA3D0(void);
void prepare_dual_context_records(s32);
void configure_view_projection_state(void *, f32, f32);
void transform_four_vectors_with_two_global_matrices(void *);
void func_0020C4E0(void *);
extern u8 *D_00428160;

void func_001B1D70(void)
{
    u8 *p = D_00428160;
    f32 x;
    initialize_identity_matrix(0);
    func_001AA3D0();
    prepare_dual_context_records(0);
    if (*((s8 *)(D_00428160 + 0x89b5)) == 1) {
        return;
    }
    configure_view_projection_state(p, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(p + 0x60);
    func_0020C4E0(p + 0x60);
    if (*((s32 *)(p + 0x892C)) == 0) {
        if (*((s8 *)(p + 0x8AF2))) {
            x = (*((f32 *)(p + 0x8970)) += 0.07f * *((f32 *)(p + 0x8930)));
            if (!(x <= 1.0f))
                *((f32 *)(p + 0x8970)) = 1.0f;
        } else {
            x = (*((f32 *)(p + 0x8970)) -= 0.1f * *((f32 *)(p + 0x8930)));
            if (x < 0.0f)
                *((f32 *)(p + 0x8970)) = 0.0f;
        }
        if (*((s32 *)(p + 0x8968)) == 0x200800) {
            x = *((f32 *)(p + 0x8970));
            *((f32 *)(p + 0x896C)) = 0.75f * (x * x);
        } else {
            x = *((f32 *)(p + 0x8970));
            *((f32 *)(p + 0x896C)) = x * x;
        }
    }
}
