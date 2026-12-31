#include "m2c_prelude.h"
typedef struct Spline {
    f32 x[4];
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d[4];
    u32 flags;
} Spline;
void build_natural_cubic_spline_coefficients(Spline *spline)
{
    f32 h[4];
    f32 alpha[4];
    f32 l[4];
    f32 mu[4];
    f32 z[4];
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++)
        h[i] = spline->x[i + 1] - spline->x[i];
    for (i = 1; i < 3; i++)
        alpha[i] = 3.0f * (spline->a[i + 1] - spline->a[i]) / h[i] - 3.0f * (spline->a[i] - spline->a[i - 1]) / h[i - 1];
    l[0] = l[3] = 1.0f;
    mu[0] = z[0] = z[3] = 0.0f;
    for (i = 1; i < 3; i++) {
        l[i] = 2.0f * (spline->x[i + 1] - spline->x[i - 1]) - h[i - 1] * mu[i - 1];
        mu[i] = h[i] / l[i];
        z[i] = (alpha[i] - h[i - 1] * z[i - 1]) / l[i];
    }
    spline->c[3] = 0.0f;
    for (j = 2; j >= 0; j--) {
        spline->c[j] = z[j] - mu[j] * spline->c[j + 1];
        spline->b[j] = (spline->a[j + 1] - spline->a[j]) / h[j] - h[j] * (spline->c[j + 1] + 2.0f * spline->c[j]) / 3.0f;
        spline->d[j] = (spline->c[j + 1] - spline->c[j]) / (3.0f * h[j]);
    }
    spline->flags |= 0x100;
}
