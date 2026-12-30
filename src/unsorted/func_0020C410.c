#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;
typedef struct Matrix {
    Vector rows[4];
} Matrix;
extern Vector D_004D3470[], D_004D3480[], D_004D3490[];
extern Vector D_004D34A0[], D_004D34B0[], D_004D34C0[];

/* Keeps the last listener position and its axes, then takes the new ones from
 * the current matrix. */
void func_0020C410(Vector *position)
{
    Matrix matrix;
    Vector *destination;

    vu_copy(&D_004D34A0[0], &D_004D3470[0]);
    destination = &D_004D34B0[0];
    vu_copy(destination, &D_004D3480[0]);
    destination = &D_004D34C0[0];
    vu_copy(destination, &D_004D3490[0]);
    vu_store_transform(&matrix);
    vu_copy(&D_004D3470[0], position);
    D_004D3480[0].x = matrix.rows[0].y;
    D_004D3480[0].y = matrix.rows[1].y;
    D_004D3480[0].z = matrix.rows[2].y;
    D_004D3480[0].w = 1.0f;
    D_004D3490[0].x = matrix.rows[0].x;
    D_004D3490[0].y = matrix.rows[1].x;
    D_004D3490[0].z = matrix.rows[2].x;
    D_004D3490[0].w = 1.0f;
}
