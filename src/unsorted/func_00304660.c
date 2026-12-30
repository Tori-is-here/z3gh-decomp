#include "m2c_prelude.h"

M2C_UNK func_00304170();
M2C_UNK func_00304180();
M2C_UNK func_00304350();
u8 *allocate_pool_block();
M2C_UNK memset_00125858();
u8 *register_tcb();
extern M2C_UNK D_004272E0[];
extern M2C_UNK D_004272F0[];

u8 *func_00304660(s8 arg0, s8 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5, s16 arg6, s32 arg7, s32 arg8)
{
    u8 *temp_s1;
    u8 *temp_v0;
    temp_s1 = register_tcb(&func_00304170, 0, arg5, 8, 2, &D_004272E0);
    temp_v0 = (*((u8 **)(temp_s1 + 0x30)) = allocate_pool_block(0x5A8, 0, &D_004272F0, 0x66));
    memset_00125858(temp_v0, 0, 0x5A8);
    *((s32 *)temp_v0) = arg7;
    *((s32 *)(temp_v0 + 4)) = arg8;
    *(temp_v0 + 9) = arg1;
    *(temp_v0 + 0xA) = 1;
    *(temp_v0 + 0xB) = arg0;
    *((s16 *)(temp_v0 + 0xE)) = arg6;
    *((s32 *)(temp_v0 + 0x24)) = arg4;
    func_00304180(temp_s1, arg2);
    func_00304350(temp_s1, 6, arg3);
    return temp_s1;
}
