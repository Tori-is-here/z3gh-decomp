/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003B6DB8: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003b6db8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct _timer_alarm sceTimerAlarm;
struct _timer_alarm {
    sceTimerAlarm *next;
    sceTimerAlarm *prev;
    unsigned char pad08[0x8];
    unsigned long interval;
    unsigned long elapsed;
    unsigned long start;
};
typedef struct _timer_ctl {
    unsigned long ovf;
    unsigned char pad08[0x10];
    sceTimerAlarm *alarms;
} sceTimerCtl;
extern sceTimerCtl D_003A46C8;
void func_00115110(sceTimerAlarm *a)
{
    sceTimerAlarm *prev;
    sceTimerAlarm *cur;
    unsigned long t;

    t = (a->start + a->interval) - a->elapsed;
    prev = 0;
    cur = D_003A46C8.alarms;
    while (cur != 0) {
        if (t < (cur->start + cur->interval) - cur->elapsed) {
            break;
        }
        prev = cur;
        cur = prev->next;
    }
    a->prev = prev;
    a->next = cur;
    if (cur != 0) {
        cur->prev = a;
    }
    if (prev != 0) {
        prev->next = a;
    } else {
        D_003A46C8.alarms = a;
    }
}
