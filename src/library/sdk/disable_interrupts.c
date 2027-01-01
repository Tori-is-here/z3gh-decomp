#include "common.h"

s32 disable_interrupts(void)
{
    s32 enabled;
    s32 status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        do {
            __asm__ volatile("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    return enabled != 0;
}
