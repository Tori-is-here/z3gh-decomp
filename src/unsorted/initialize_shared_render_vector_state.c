#include "m2c_prelude.h"
#include "vu_inline.h"
extern s8 D_00428074;
extern s32 D_00428470;
extern s32 D_00428474;
extern f32 g_render_scalar_value;
extern f32 D_00428478;
extern f32 D_00427980;
extern u64 D_00427CA0;
extern f32 D_0040D450[];
extern f32 D_0040D454[];
extern f32 D_0040D458[];
extern f32 D_0040D45C[];
extern f32 D_0040D460[];
extern f32 D_0040D464[];
extern f32 D_0040D468[];
extern f32 D_0040D46C[];
extern f32 D_0040D470[];
extern f32 D_0040D480[];
extern f32 D_0040D484[];
extern f32 D_0040D488[];
extern f32 D_0040D48C[];
extern void set_weighted_vec4_state(void *);
static inline f32 get_scale(void)
{
    return D_00428074 != 3 ? 1.0f : 1.2f;
}
void initialize_shared_render_vector_state(void)
{
    D_00428470 = 0;
    g_render_scalar_value = get_scale();
    D_0040D450[0] = 0.0f;
    D_0040D454[0] = 0.0f;
    D_0040D458[0] = -1.0f;
    D_0040D45C[0] = 1.0f;
    D_00428474 = 0;
    D_0040D460[0] = 0.0f;
    D_0040D464[0] = -1.0f;
    D_0040D468[0] = 0.0f;
    D_0040D46C[0] = 1.0f;
    D_00428478 = 0.01f;
    vu_clear(D_0040D470);
    D_0040D480[0] = 0.0f;
    D_0040D484[0] = 0.0f;
    D_00427980 = 0.1f;
    D_0040D488[0] = 0.0f;
    D_0040D48C[0] = 1.0f;
    D_00427CA0 = 0x42;
    set_weighted_vec4_state(0);
}
