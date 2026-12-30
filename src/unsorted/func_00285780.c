#include "m2c_prelude.h"

s32 allocate_pool_block();
M2C_UNK memset_00125858();
s32 register_tcb();
extern M2C_UNK D_00422CF0[];
extern M2C_UNK D_00422D00[];
extern s32 D_00427C40;
extern s32 D_00427C44;
extern u8 *D_004283B8;
extern void func_002854C0();

void func_00285780(s64 arg0, s32 arg1)
{
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s64 var_s2;
    u8 *temp_s0;
    u8 *temp_s0_2;
    var_s2 = arg0;
    var_s1 = arg1;
    temp_s0 = D_004283B8;
    temp_v0 = register_tcb(&func_002854C0, 0, 0x2000, 8, 2, D_00422CF0);
    *(s32 *)(temp_s0 + 0x14) = temp_v0;
    temp_s0_2 = (u8 *)(temp_v0 + 0x30);
    temp_v0_2 = allocate_pool_block(0x48, 0, D_00422D00, 0xA1);
    *(s32 *)(temp_s0_2 + 8) = temp_v0_2;
    memset_00125858(temp_v0_2, 0, 0x48);
    if ((s8)var_s2 == -1) {
        var_s2 = *(s8 *)&D_00427C40;
    }
    if ((s8)var_s1 == -1) {
        var_s1 = *(s8 *)&D_00427C44;
    }
    D_00427C40 = (s8)var_s2;
    D_00427C44 = (s8)var_s1;
    *(s8 *)(temp_s0_2 + 4) = (s8)var_s2;
    *(s8 *)(temp_s0_2 + 5) = (s8)var_s1;
}
