#include "m2c_prelude.h"

extern u8 *D_00428500;
extern f32 D_0042803C;
extern void func_002E4130();
void func_002E4570(void)
{
    u8 *menu = D_00428500;
    *(f32 *)(menu + 0x3C8) += D_0042803C;
    if (!(*(f32 *)(menu + 0x3C8) <= 60.0f))
        *(void **)(menu + 0x370) = func_002E4130;
}
