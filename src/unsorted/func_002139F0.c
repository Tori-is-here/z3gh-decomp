#include "m2c_prelude.h"
#include "vu_inline.h"

void func_0020F600(u8 *, u8 *, s32, float);
void save_vu_matrix_and_load_optional(u8 *);
extern s32 g_render_data_base;
extern s8 D_0051E750[];

void func_002139F0(u8 *arg0)
{
    u8 *temp_s1 = arg0 + 0x20;
    u8 *temp_a1 = (u8 *)(g_render_data_base + *((s16 *)(arg0 + 0x1C)) * 0x2030 + 0x830);
    u8 *temp_s0 = ((u8 *)D_0051E750) + *((s16 *)(arg0 + 0x66)) * 0x2140;
    if (*((s32 *)(arg0 + 0x4C)) & 0x40) {
        func_0020F600(temp_s0, *((u8 **)(temp_a1 + 0x1354)), *((s32 *)(temp_s1 + 0x3C)),
                     *((float *)(temp_s0 + 0x18)));
    } else {
        func_0020F600(temp_s0, temp_a1, *((s32 *)(temp_s1 + 0x3C)), *((float *)(temp_s0 + 0x18)));
    }
    temp_s1 = ((u8 *)D_0051E750) + *((s16 *)(temp_s1 + 0x46)) * 0x2140 + 0x40;
    save_vu_matrix_and_load_optional(temp_s1);
    vu_load_position(temp_s0);
    vu_store_transform(temp_s1);
    vu_restore_transform();
}
