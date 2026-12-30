#include "m2c_prelude.h"

M2C_UNK func_0025EBA0();
extern u8 *g_render_data_base;
extern u8 *D_00543284[64];

s32 func_0025FB70(void *arg0, u8 *arg1)
{
    s32 temp_s1;
    u8 *temp_s0;
    temp_s1 = *(*((s32 **)(((s8 *)arg1) + 0x2C)));
    temp_s0 = D_00543284[0];
    func_0025EBA0(*((s32 *)(((s8 *)(*((u8 **)(((s8 *)g_render_data_base) + 0x8974)))) + 0x1350)),
                 *((s32 *)(((s8 *)(*((u8 **)(((s8 *)g_render_data_base) + 0x8978)))) + 0x1350)));
    if (temp_s0 != ((void *)0)) {
        *((f32 *)(((s8 *)temp_s0) + 0x40)) = (f32)temp_s1;
    }
    if (D_00543284[0] != ((void *)0)) {
        *((s32 *)(((s8 *)D_00543284[0]) + 0x3C)) = 0x42C80000;
    }
    return 1;
}
