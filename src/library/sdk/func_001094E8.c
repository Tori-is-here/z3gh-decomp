#include "common.h"

typedef struct Packet {
    u32 size;
    u32 address;
} Packet;

s32 func_001094E8(s32 arg0, Packet *arg1)
{
    *(volatile u32 *)0x1000E010 = 16;
    if (arg1->size == 0) {
        __asm__ volatile("sync\n\tei");
        return 1;
    }
    if (arg1->size > 0xFFFF) {
        *(volatile u32 *)0x1000B410 = arg1->address;
        *(volatile u32 *)0x1000B420 = 0xFFFF;
        *(volatile u32 *)0x1000B400 = 0x101;
        arg1->address = (arg1->address + 0xFFFF0) & 0xFFFFFFF;
        arg1->size -= 0xFFFF;
    } else {
        *(volatile u32 *)0x1000B410 = arg1->address;
        *(volatile u32 *)0x1000B420 = arg1->size;
        *(volatile u32 *)0x1000B400 = 0x101;
        arg1->size = 0;
    }
    __asm__ volatile("sync\n\tei");
    return 0;
}
