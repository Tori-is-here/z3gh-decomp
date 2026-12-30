#include "m2c_prelude.h"

u8 * register_tcb();
extern M2C_UNK func_001CC130[];
extern M2C_UNK func_001CC160[];
extern s32 D_00428160;
extern const char D_004208C0[];

s32 func_001CD7C0(u8 **arg0, u8 *arg1)
{
    s32 temp_s0;
    u8 *temp_s2;
    u8 *temp_v0;
    s32 temp_s1;
    u8 *temp_v1;
    temp_v1 = *((u8 **)(arg1 + 0x2C));
    temp_s1 = *((s32 *)temp_v1);
    temp_s0 = *((s32 *)(temp_v1 + 4));
    temp_s2 = *((u8 **)(((u8 *)(*((s32 *)(temp_v1 + 8)) * 4)) + D_00428160 + 0x8974));
    temp_v0 = register_tcb(func_001CC160, 0, *((s32 *)(*arg0 + 0x10)), *((s32 *)(*arg0 + 0x14)),
                           *((s32 *)(*arg0 + 0x18)), D_004208C0);
    *((s32 *)(temp_v0 + 0x30)) = 0;
    *((f32 *)(temp_v0 + 0x34)) = temp_s1;
    *((M2C_UNK **)(temp_v0 + 0x38)) = func_001CC130;
    *((s32 *)(temp_v0 + 0x3C)) = *((s32 *)(temp_s2 + 0x1350)) + 2;
    *((s32 *)(temp_v0 + 0x40)) = temp_s0;
    return 1;
}
