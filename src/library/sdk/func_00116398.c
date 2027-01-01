#include "common.h"

static __inline__ void *get_gp(void)
{
    void *gp;

    __asm__ volatile("move %0, $28" : "=r"(gp));
    return gp;
}

s32 disable_interrupts(void);
s32 enable_interrupts(void);

typedef struct Entry {
    void (*function)(s32, s32);
    s32 argument;
    void *gp;
    s32 unknown_0C;
} Entry;

extern Entry D_00430388[];
extern Entry *D_003A46E8;
extern s32 D_003A46EC;

s32 func_00116398(s32 arg0, void (*arg1)(s32, s32), s32 arg2)
{
    Entry *entries;
    s32 count;
    s32 enabled;
    if (arg0 < 0) {
        arg0 &= 0x7FFFFFFF;
        entries = D_00430388;
        count = 32;
    } else {
        entries = D_003A46E8;
        count = D_003A46EC;
    }
    if ((u32)arg0 >= count)
        return 0x80000069;
    enabled = disable_interrupts();
    entries[arg0].function = arg1;
    entries[arg0].argument = arg2;
    entries[arg0].gp = get_gp();
    if (enabled != 0)
        enable_interrupts();
    return 0;
}
