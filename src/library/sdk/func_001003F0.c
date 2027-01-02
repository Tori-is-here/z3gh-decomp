#include "common.h"

#define VIF1_FBRST (*(volatile u32 *)0x10003C10)
#define VIF1_ERR (*(volatile u32 *)0x10003C20)
#define VIF1_FIFO (*(volatile Quad *)0x10005000)
#define GIF_CTRL (*(volatile u32 *)0x10003000)

typedef s32 Quad __attribute__((mode(TI)));

extern Quad D_003A2E20[];

/* Resets VIF1, VU1 and the GIF. */
void func_001003F0(void)
{
    u32 value = 0;

    VIF1_FBRST = 1;
    VIF1_ERR = 2;
    __asm__ volatile(
        "sync\n\tcfc2 %0, $28\n\tori %0, %0, 0x200\n\tctc2 %0, $28\n\tsync.p"
        : : "r"(value));
    VIF1_FIFO = D_003A2E20[0];
    VIF1_FIFO = D_003A2E20[1];
    GIF_CTRL = 1;
}
