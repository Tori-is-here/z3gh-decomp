#include "common.h"

typedef struct Info {
    volatile s32 index;
    volatile s32 busy;
    s32 left;
    u32 address;
    s32 count;
} Info;

#define REG(a) (*(volatile u32 *)(a))

s32 func_001093A0(s32 arg0, Info *arg1)
{
    s32 last;

    REG(0x1000E010) = 8;
    arg1->index++;
    if (REG(0x1000B020) != 0 || (REG(0x1000B000) & 0x100)) {
        arg1->busy = 1;
        __asm__ volatile("sync\n\tei");
        return 0;
    }
    last = arg1->count - 1;
    if (arg1->index < last) {
        REG(0x1000B010) = arg1->address;
        REG(0x1000B020) = 0xFFC0;
        REG(0x1000B000) = 256;
        REG(0x10002000) = 0x700003FF;
        arg1->address = (arg1->address + 0xFFC00) & 0xFFFFFFF;
    } else if (arg1->index == last) {
        arg1->left -= arg1->index * 1023;
        REG(0x1000B010) = arg1->address;
        REG(0x1000B020) = arg1->left << 6;
        REG(0x1000B000) = 256;
        REG(0x10002000) = arg1->left | 0x70000000;
    }
    __asm__ volatile("sync\n\tei");
    return 0;
}
