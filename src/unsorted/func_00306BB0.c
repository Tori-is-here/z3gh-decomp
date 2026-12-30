#include "m2c_prelude.h"

M2C_UNK func_001F3600();
s32 func_002ED7B0();
M2C_UNK func_002ED7D0();
extern void *D_00428554;

extern void func_002F3030();
extern u8 D_00578830[]; extern void func_00306AC0();
void func_00306BB0(void *arg0)
{
    *((s32 *)(((s8 *)D_00428554) + 0x294)) = *((s32 *)(((s8 *)D_00428554) + 0x294)) + 1;
    if (func_002ED7B0() <= 2) {
        return;
    }
    func_002ED7D0();
    func_002F3030(D_00578830 + 0x10);
    func_001F3600(-1, 0);
    *((void **)(((s8 *)arg0) + 0x1C)) = (func_00306AC0 == 0) ? (0) : (func_00306AC0);
}
