#include "common.h"

/* Stores a word with the processor in kernel mode: interrupts off, mode bits changed, and eret back to the caller. */
void func_00114B90(s32 *address, s32 value)
{
    u32 enabled;
    u32 status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled != 0) {
        do {
            __asm__ volatile("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    __asm__ volatile("mfc0 %0, $12\n\tsync.p" : "=r"(status));
    status = ((status | 6) ^ 2) | enabled;
    __asm__ volatile("mtc0 %0, $12\n\tsync.p" : : "r"(status));
    *address = value;
    __asm__ volatile("mtc0 $31, $30\n\tsync.p\n\teret\n\tnop");
}
