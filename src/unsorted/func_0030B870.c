#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();

void func_0030B870(u8 *arg0)
{
    f32 temp_f3;
    void *temp_v1;
    u8 *temp_v1_2;
    u8 *data;
    data = arg0 + 0x30;
    temp_v1 = *((void **)(data + 0x18));
    *((f32 *)(((s8 *)temp_v1) + 0xC)) += *((f32 *)(data + 0x10));
    temp_v1_2 = *((void **)(data + 0x18));
    temp_f3 = *((f32 *)(data + 0x8));
    if (!(*((f32 *)(((s8 *)temp_v1_2) + 0xC)) * *((s32 *)(data + 0x14)) <=
          temp_f3 * *((s32 *)(data + 0x14)))) {
        *((f32 *)(((s8 *)temp_v1_2) + 0xC)) = temp_f3;
        temp_v1 = arg0 + 0x30;
        *(((s8 *)(*((void **)(((s8 *)temp_v1) + 0x18)))) + 4) = 1;
        retire_tcb_record();
    }
}
