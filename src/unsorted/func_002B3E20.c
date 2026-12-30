#include "m2c_prelude.h"
#include "vu_inline.h"
extern f32 D_00434750[];
extern f32 D_0043475C[];
static inline void setw(f32 w) { *D_0043475C = w; }
s32 func_002B3E20(void *arg0, u8 *arg1)
{
    union {
        u128 align;
        f32 v[4];
        u32 words[4];
    } local;
    f32 *src = *((f32 **)(arg1 + 0x2C));
    f32 z;
    f32 y;
    f32 x;
    x = src[0];
    y = src[1];
    z = src[2];
    local.v[0] = z;
    local.words[3] = 0x3F800000;
    local.v[1] = y;
    local.v[2] = x;
    {
        void *vp_0 = D_00434750;
        void *vp_1 = local.v;
        vu_copy(vp_0, vp_1);
    }
    setw(0.0f);
    return 1;
}
