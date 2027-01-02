#include "common.h"

/* Writes back the data cache lines, in both ways, that hold addresses from start to end. */
void _sceSDC(u32 start, u32 end)
{
    s32 index;
    u32 address;

    for (index = 0; index < 4096; index += 64) {
        __asm__ volatile("sync\n\tcache 0x10, 0(%0)\n\tsync" : : "r"(index));
        __asm__ volatile("mfc0 %0, $28" : "=r"(address));
        address = (address & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            __asm__ volatile("sync\n\tcache 0x14, 0(%0)\n\tsync" : : "r"(index));
        }
        __asm__ volatile("sync\n\tcache 0x10, 1(%0)\n\tsync" : : "r"(index));
        __asm__ volatile("mfc0 %0, $28" : "=r"(address));
        address = (address & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            __asm__ volatile("sync\n\tcache 0x14, 1(%0)\n\tsync" : : "r"(index));
        }
        __asm__ volatile("sync");
    }
}
