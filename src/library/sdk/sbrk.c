#include "common.h"

extern s32 D_003A3014;

s32 *__errno(void);
u32 func_0010A240(void);

u32 sbrk(s32 arg0)
{
    s32 status;
    s32 enabled;
    u32 old;
    u32 next;

    __asm__ volatile("mfc0 %0, $12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    next = D_003A3014 + arg0;
    if (func_0010A240() < next) {
        *__errno() = 12;
        if (enabled)
            __asm__ volatile("ei");
        return 0xFFFFFFFF;
    }
    old = D_003A3014;
    D_003A3014 = next;
    if (enabled)
        __asm__ volatile("ei");
    return old;
}
