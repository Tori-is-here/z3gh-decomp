#include "m2c_prelude.h"
typedef struct Projection {
    f32 scale_x;
    f32 scale_y;
    u8 unknown_08[8];
    f32 extent_x;
    f32 extent_y;
    f32 center_x;
    f32 center_y;
} Projection;
extern s8 D_00428084;
extern s32 D_0042805C;
extern u32 D_00428094, D_00428098;
extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
static inline f32 absolute(f32 value)
{
    f32 result;
    asm volatile {
        abs.s result, value
    }
    return result;
}
void func_001327B0(Projection *projection, s32 is_absolute, f32 x, f32 y)
{
    if (!is_absolute) {
        if (D_00428084) {
            x *= D_00428094 / D_004280AC;
            y *= D_00428098 / D_004280B0;
        } else {
            x *= D_00428094 / D_0042808C;
            y *= D_00428098 / D_00428090;
        }
        if (D_0042805C & 2)
            x *= 0.75f;
    }
    projection->center_x = 2048.0f + x;
    projection->center_y = 2048.0f + y;
    projection->scale_x = (2047.0f - absolute(x)) / projection->extent_x;
    projection->scale_y = (2047.0f - absolute(y)) / projection->extent_y;
}
