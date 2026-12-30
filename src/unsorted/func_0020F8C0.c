#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 D_00412610[];
extern const u8 g_mode_vu_render_state_context_003A7000[];
extern void invert_affine_matrix_or_current_vu_transform(f32 matrix[16]);
extern void save_vu_matrix_and_load_optional(const void *matrix);

void func_0020F8C0(void *output, const void *source, const void *position, s32 mode)
{
    f32 inverse[16] __attribute__((aligned(16)));
    f32 basis[16] __attribute__((aligned(16)));
    if (source != 0) {
        f32 *copy = inverse;
        asm volatile {
            lqc2 vf1, 0(source)
            lqc2 vf2, 0x10(source)
            lqc2 vf3, 0x20(source)
            lqc2 vf4, 0x30(source)
            sqc2 vf1, 0(copy)
            sqc2 vf2, 0x10(copy)
            sqc2 vf3, 0x20(copy)
            sqc2 vf4, 0x30(copy)
        }
    } else {
        f32 *copy = inverse;
        const u8 *fallback = D_00412610;
        asm volatile {
            lqc2 vf1, 0(fallback)
            lqc2 vf2, 0x10(fallback)
            lqc2 vf3, 0x20(fallback)
            lqc2 vf4, 0x30(fallback)
            sqc2 vf1, 0(copy)
            sqc2 vf2, 0x10(copy)
            sqc2 vf3, 0x20(copy)
            sqc2 vf4, 0x30(copy)
        }
    }
    invert_affine_matrix_or_current_vu_transform(inverse);
    {
        f32 *copy = basis;
        const u8 *identity = g_mode_vu_render_state_context_003A7000;
        asm volatile {
            lqc2 vf1, 0(identity)
            lqc2 vf2, 0x10(identity)
            lqc2 vf3, 0x20(identity)
            lqc2 vf4, 0x30(identity)
            sqc2 vf1, 0(copy)
            sqc2 vf2, 0x10(copy)
            sqc2 vf3, 0x20(copy)
            sqc2 vf4, 0x30(copy)
        }
    }
    if (mode & 1) {
        basis[5] = inverse[5];
        basis[6] = inverse[6];
        basis[9] = inverse[9];
        basis[10] = inverse[10];
    }
    if (mode & 2) {
        basis[0] = inverse[0];
        basis[2] = inverse[2];
        basis[8] = inverse[8];
        basis[10] = inverse[10];
    }
    if (mode & 4) {
        basis[0] = inverse[0];
        basis[1] = inverse[1];
        basis[4] = inverse[4];
        basis[5] = inverse[5];
    }
    if (output != 0) {
        save_vu_matrix_and_load_optional(output);
        vu_load_transform(basis);
        vu_load_position((void *)position);
        vu_store_transform(output);
        vu_restore_transform();
    } else {
        vu_load_transform(basis);
        vu_load_position((void *)position);
    }
}
