#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CEA40(void *arg0, void *arg1) {
    s32 *temp_a2;

    temp_a2 = M2C_FIELD(arg1, s32 **, 0x2C);
    {s32 i = temp_a2[1] * 4; s32 j = temp_a2[0];
    M2C_FIELD(arg1, s32 *, 0) = *(s32 *)(*(s32 *)((u8 *)(i + g_render_data_base) + 0x8974) + j * 0x680 + 0xBA0);}
    if (0) M2C_FIELD(arg1, s32 *, 0) = *(s32 *)(*(s32 *)((u8 *)(g_render_data_base + (temp_a2[1] << 2)) + 0x8974) + temp_a2[0] * 0x680 + 0xBA0);
    return 1;
}
