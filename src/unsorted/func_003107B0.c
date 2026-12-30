#include "m2c_prelude.h"

M2C_UNK memset_00125858();
void * register_tcb(void *fn, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern void *D_00428554;
extern u8 D_004274A0[];
extern void func_00310550();

void func_003107B0(void)
{
    void *temp_v0;

    M2C_FIELD(D_00428554, void **, 0x3C) = register_tcb(&func_00310550, 0, 0x3000, 0x200, 0x2000, D_004274A0);
    temp_v0 = M2C_FIELD(D_00428554, void **, 0x3C);
    memset_00125858((u8 *)temp_v0 + 0x30, 0, 0xC);
}
