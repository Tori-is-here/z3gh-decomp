#include "m2c_prelude.h"
extern volatile s32 D_00428030, D_00428038, D_00428048, D_0042804C;
extern volatile s8 D_00428060, D_00428064, D_00428068, D_0042806C;
extern s32 func_0010A150(void);
void func_00148870(void)
{
    D_00428030 = 0;
    D_00428060 = 0;
    D_00428064 = 1;
    D_0042806C = 0;
    D_00428068 = 0;
    D_00428038 = 0;
    D_0042804C = func_0010A150();
    D_00428048 = 1;
    *(volatile u32 *)0x1000E020 = 0x307031F;
    asm { sync.l }
    *(volatile u32 *)0x10000000 = 0;
    *(volatile u32 *)0x10000010 = 0xC82;
}
