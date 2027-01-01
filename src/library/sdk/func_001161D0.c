/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    void *callback;
    void *arg;
} Alarm;
extern Alarm *D_00430380;
int disable_interrupts(void);
int enable_interrupts(void);
int func_001156A0(int);
int func_001161D0(int id)
{
    Alarm *alarm;
    int intr;
    alarm = (Alarm *)(((unsigned int)id >> 8) << 4);
    intr = disable_interrupts();
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0) {
        if (intr)
            enable_interrupts();
        return 0x80008002;
    }
    {
        int c = alarm->counter;
        __asm__ volatile("1:");
        func_001156A0(c);
    }
    alarm->next = D_00430380;
    D_00430380 = alarm;
    alarm->counter = 0;
    if (intr)
        enable_interrupts();
    return 0;
}
