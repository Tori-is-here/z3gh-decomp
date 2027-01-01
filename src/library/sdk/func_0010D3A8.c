#include "common.h"

static __inline__ void *get_gp(void)
{
    void *gp;

    __asm__ volatile("move %0, $28" : "=r"(gp) : : "memory");
    return gp;
}

typedef struct Entry {
    void (*function)(void);
    void *argument;
    void *gp;
} Entry;

typedef struct Table {
    u8 pad_00[0xC];
    Entry *first;
    s32 unknown_10;
    Entry *second;
} Table;

extern Table D_00429618;

void func_0010D3A8(s32 arg0, void (*arg1)(void), void *arg2)
{
    if ((s32)arg0 < 0) {
        D_00429618.first[arg0 & 0x7FFFFFFF].function = arg1;
        D_00429618.first[arg0 & 0x7FFFFFFF].argument = arg2;
        D_00429618.first[arg0 & 0x7FFFFFFF].gp = get_gp();
    } else {
        D_00429618.second[arg0].function = arg1;
        D_00429618.second[arg0].argument = arg2;
        D_00429618.second[arg0].gp = get_gp();
    }
}
