#include "common.h"

s32 enable_interrupts(void)
{
    s32 status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    status &= 0x10000;
    __asm__ volatile("ei");
    return status != 0;
}
