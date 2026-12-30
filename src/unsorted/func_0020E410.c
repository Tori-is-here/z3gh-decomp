#include "m2c_prelude.h"

extern s8 D_00428074;
extern void *D_00428160;

typedef struct {
  u8 pad[0x2118];
  f32 v18, v1C, v20, v24, v28, v2C, v30, v34;
} S;

static inline s32 getv(void) { if (D_00428160 != 0) return *(s32 *)((s8 *)D_00428160 + 0x892C); return 0; }
void func_0020E410(S *a)
{
    f32 f3;
    if (getv() == 0) {
        if (D_00428160 != 0) {
            f3 = *((f32 *)(((s8 *)D_00428160) + 0x8930));
        } else {
            f3 = (D_00428074 != 3) ? (1.0f) : (1.2f);
        }
        a->v20 += a->v18 * f3;
        a->v24 += a->v1C * f3;
        if (a->v20 < 0.0f) {
            a->v20 += 1.0f;
        }
        if (a->v24 < 0.0f) {
            a->v24 += 1.0f;
        }
        if (!(a->v20 <= 1.0f)) {
            a->v20 -= 1.0f;
        }
        if (!(a->v24 <= 1.0f)) {
            a->v24 -= 1.0f;
        }
        a->v30 += a->v34 * f3;
        a->v28 += a->v2C * f3;
        if (a->v28 < 0.0f) {
            a->v28 = 0.0f;
        }
        if (!(a->v28 <= 1.0f)) {
            a->v28 = 1.0f;
        }
    }
}
