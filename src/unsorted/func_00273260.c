#include "m2c_prelude.h"

M2C_UNK func_0031C640();
M2C_UNK memset_00125858();
s32 register_tcb(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern void *D_00428394;
extern char D_00422A48[];
extern void func_002730E0();

void func_00273260(void)
{
    *((s32 *)(((s8 *)D_00428394) + 0x10)) = register_tcb(&func_002730E0, 0, 0x3000, 0x200, 2, D_00422A48);
    memset_00125858(*((s32 *)(((s8 *)D_00428394) + 0x10)) + 0x30, 0, 0x1C);
}
