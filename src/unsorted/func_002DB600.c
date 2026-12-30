#include "m2c_prelude.h"

extern u8 *D_00428504;
extern void func_002DB3A0(void);
void func_002DB600(void)
{
    *(s32 *)(D_00428504 + 0x1C) = 5;
    func_002DB3A0();
}
