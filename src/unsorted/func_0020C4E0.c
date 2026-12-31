#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Matrix {
    Vector rows[4];
} Matrix;

extern Vector D_004D3470[], D_004D3480[], D_004D3490[];
extern void save_vu_matrix_and_load_optional(const Matrix *);
extern void invert_affine_matrix_or_current_vu_transform(const Matrix *);

static inline void vu_copy_transform(void *dst, const void *a)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0x10(a)
        lqc2 vf3, 0x20(a)
        lqc2 vf4, 0x30(a)
        sqc2 vf1, 0(dst)
        sqc2 vf2, 0x10(dst)
        sqc2 vf3, 0x20(dst)
        sqc2 vf4, 0x30(dst)
    }
}

/* Sets the listener's position and axes from a view matrix, or from the
 * current transform when there is none. */
void func_0020C4E0(const Matrix *view)
{
    Matrix matrix;

    if (view != 0)
        vu_copy_transform(&matrix, view);
    else
        vu_store_transform(&matrix);
    D_004D3480[0].x = matrix.rows[0].y;
    D_004D3480[0].y = matrix.rows[1].y;
    D_004D3480[0].z = matrix.rows[2].y;
    D_004D3480[0].w = 1.0f;
    D_004D3490[0].x = matrix.rows[0].x;
    D_004D3490[0].y = matrix.rows[1].x;
    D_004D3490[0].z = matrix.rows[2].x;
    D_004D3490[0].w = 1.0f;
    save_vu_matrix_and_load_optional(&matrix);
    invert_affine_matrix_or_current_vu_transform(0);
    vu_store_position(&D_004D3470[0]);
    vu_restore_transform();
}
