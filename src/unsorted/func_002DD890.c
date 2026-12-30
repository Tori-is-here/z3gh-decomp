#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_00428500;
void func_002DD890(f32 *offset, f32 *color)
{
    u8 *context = D_00428500;
    f32 time;
    vu_copy(color, context + 0x3E0);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    time = *(f32 *)(context + 0x3C4);
    if (time >= 30.0f) {
        offset[1] = 167.0f;
        color[3] = 0.0f;
        offset[0] = -52.0f;
    } else if (time >= 15.0f) {
        color[3] = 0.0f;
        time = (*(f32 *)(context + 0x3C4) - 15.0f) / 15.0f;
        offset[1] = 167.0f * time;
        offset[0] = -52.0f * time;
    } else {
        color[3] = 1.0f - time / 15.0f;
    }
}
