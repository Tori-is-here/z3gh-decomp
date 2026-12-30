#include "m2c_prelude.h"

M2C_UNK func_0021D3C0();
M2C_UNK func_00243BE0();
extern void *D_00428160;
extern s32 D_00428270;

void func_0021DA80(void)
{
    if (1 == M2C_FIELD(D_00428160, s8 *, 0x89b5)) {
        return;
    }
    if (0x80000000 & D_00428270) {
        func_0021D3C0(D_00428270);
        func_00243BE0();
    }
}
