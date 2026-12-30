#include "m2c_prelude.h"

extern s32 D_00428160;

s32 func_001D0790(void *arg0, void *arg1)
{
    void *temp_a0;
    void *temp_v1;
    temp_v1 = *((void **)(((s8 *)arg1) + 0x2C));
    {
        s32 b = *((s32 *)temp_v1);
        s32 a = *((s32 *)(((s8 *)temp_v1) + 4));
        s32 k = *((s32 *)(((s8 *)temp_v1) + 8));
        temp_a0 = *((void **)(((u8 *)(k * 4)) + D_00428160 + 0x8974));
        *((s16 *)(((s8 *)temp_a0) + 0x1AD2)) = a;
        *((s16 *)(((s8 *)temp_a0) + 0x1AD4)) = b;
    }
    return 1;
}
