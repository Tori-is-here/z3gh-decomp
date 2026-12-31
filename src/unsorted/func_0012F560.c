#include "m2c_prelude.h"
extern u8 D_0034F130[];
extern s32 wait_or_read_vif1_gif_busy_flags(s32, s32);
void func_0012F560(void)
{
    wait_or_read_vif1_gif_busy_flags(0, 0);
    *(volatile u32 *)0x1000A010 = 0;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A030 = (u32)D_0034F130;
    *(volatile u32 *)0x1000E010 = 4;
    asm volatile { sync }
    *(volatile u32 *)0x1000A000 = 0x145;
    asm volatile { sync }
    wait_or_read_vif1_gif_busy_flags(0, 0);
}
