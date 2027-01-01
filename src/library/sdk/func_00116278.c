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
int func_00115600(int);
int func_00116278(int id)
{
    Alarm *alarm;
    int result;
    alarm = (Alarm *)(((unsigned int)id >> 8) << 4);
    if (id < 0 || ((id ^ alarm->counter) & 0xff) != 0)
        return 0x80008002;
    result = alarm->counter;
    __asm__ volatile("1:");
    result = func_00115600(result);
    if (result == 0) {
        alarm->next = D_00430380;
        D_00430380 = alarm;
        alarm->counter = 0;
    }
    return result;
}
