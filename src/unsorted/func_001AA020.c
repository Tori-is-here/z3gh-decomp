#include "m2c_prelude.h"
#include "vu_inline.h"

s32 func_001B2D20();
u8 * register_tcb();
extern void func_001A9E20();
extern u8 D_0041F830[];

void func_001AA020(u8 *arg0)
{
    u8 *temp_v0;
    u8 *record;
    if (func_001B2D20() == 4 &&
        ((record = register_tcb(&func_001A9E20, 0, 0x5501, 0x20, 0x20000010, D_0041F830), record != 0))) {
        temp_v0 = record + 0x30;
        vu_clear(temp_v0);
        if (arg0 != 0) {
            vu_copy(temp_v0 + 0x10, arg0);
            *((float *)(temp_v0 + 0x20)) = *((float *)(arg0 + 0x14));
            *((float *)(temp_v0 + 0x24)) = *((float *)(arg0 + 0x10));
            return;
        }
        *((s32 *)(temp_v0 + 0x10)) = 0;
        *((s32 *)(temp_v0 + 0x14)) = 0x3FE66666;
        *((s32 *)(temp_v0 + 0x18)) = 0;
        *((s32 *)(temp_v0 + 0x1C)) = 0x3F800000;
        *((M2C_UNK32 *)(temp_v0 + 0x20)) = 0x3F4CCCCD;
        *((M2C_UNK32 *)(temp_v0 + 0x24)) = 0x3F19999A;
    }
}
