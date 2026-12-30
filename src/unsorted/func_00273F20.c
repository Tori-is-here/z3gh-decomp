#include "m2c_prelude.h"

M2C_UNK memset_00125858();
void * register_tcb(void *fn, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern void *D_00428398;
extern u8 D_00422A68[];
extern void func_00273E20();

void func_00273F20(void) {
    void *temp_v0;

    M2C_FIELD(D_00428398, void **, 0x10) = register_tcb(&func_00273E20, 0, 0x3200, 0x200, 0x20, D_00422A68);
    temp_v0 = M2C_FIELD(D_00428398, void **, 0x10);
    memset_00125858((u8 *)temp_v0 + 0x30, 0, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x3C;
}
