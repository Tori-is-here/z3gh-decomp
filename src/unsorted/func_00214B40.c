#include "m2c_prelude.h"

void * func_00217720(s16, s16);
M2C_UNK memset_00125858();
extern void func_002142D0();

void func_00214B40(void *arg0)
{
    u8 *temp_s0;
    u8 *temp_v0;
    int new_var;
    temp_v0 = func_00217720(*((s16 *)(((s8 *)(*((void **)(((s8 *)arg0) + 0x6C)))) + 0x1350)),
                           *((s16 *)(((s8 *)arg0) + 0x50)));
    if (temp_v0 != 0) {
        temp_s0 = temp_v0 + 0x20;
        *((void (**)())(temp_v0 + 8)) = &func_002142D0;
        *((s32 *)(temp_v0 + 0xC)) = 0;
        *((f32 *)(temp_v0 + 0x18)) = *((f32 *)(((s8 *)arg0) + 0x84));
        memset_00125858(temp_s0, 0, 0x50);
        *((s16 *)(temp_s0 + 0x48)) = *((s16 *)(((s8 *)arg0) + 0x5A));
        *((s16 *)(temp_s0 + 0x4A)) = *((s16 *)(((s8 *)arg0) + 0x5C));
        *((s32 *)(temp_s0 + 0x34)) = *((s32 *)(((s8 *)arg0) + 0x70));
        *((s16 *)(temp_s0 + 0x44)) = (new_var = *((s32 *)(((s8 *)arg0) + 0x68)));
        *((s32 *)(temp_s0 + 0x40)) = *((s32 *)(((s8 *)arg0) + 0x64));
    }
}
