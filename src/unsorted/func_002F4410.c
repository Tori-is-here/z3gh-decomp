#include "m2c_prelude.h"
extern u8 *g_render_data_base;
s32 func_002F4410(void)
{
    return *(f32 *)(g_render_data_base + 0x8970) >= 1.0f ? 2 : 1;
}
