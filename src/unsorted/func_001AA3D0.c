#include "m2c_prelude.h"

#include "projection_scale.h"
#include "vu_inline.h"
M2C_UNK memcpy_001256A0();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_view_direction_and_accumulate();
extern u8 *g_render_data_base;

void func_001AA3D0(void)
{
    ViewTransformRecord sp30;
    u8 *temp_s0;
    u8 *temp_s1;
    temp_s1 = g_render_data_base;
    temp_s0 = temp_s1 + 0xA0;
    save_vu_matrix_and_load_optional(0);
    memcpy_001256A0(&sp30, *((s32 *)(temp_s1 + 0x264)), 0x40);
    transform_view_direction_and_accumulate(&sp30, temp_s0 + 0x1B0);
    compute_projection_scale_and_apply_view((ProjectionScaleOutput *)temp_s1, &sp30, 480.0f);
    vu_store_transform(temp_s1 + 0x60);
    vu_restore_transform();
}
