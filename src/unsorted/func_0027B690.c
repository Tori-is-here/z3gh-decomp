#include "m2c_prelude.h"

M2C_UNK memset_00125858();
void * register_tcb(void *entry, s32 arg1, s32 stack, s32 size, s32 arg4, void *arg5);
extern void *D_004283A8;
extern void func_0027B490();
extern u8 D_00422B00[];

extern void func_002780A0(void);
void func_0027B690(void)
{
    void *temp_v0;
    M2C_FIELD(D_004283A8, void **, 0x20) = register_tcb(&func_0027B490, 0, 0x3000, 0x200, 4, &D_00422B00);
    temp_v0 = M2C_FIELD(D_004283A8, void **, 0x20);
    memset_00125858(((u8 *)temp_v0) + 0x30, 0, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x3C;
    func_002780A0();
}
