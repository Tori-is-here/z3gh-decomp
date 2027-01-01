#include "common.h"

typedef struct Alarm {
    void (*function)(void *);
    void *argument;
} Alarm;

extern void *D_0042C880;

void func_0010F0A0(s32 arg0, Alarm *arg1)
{
    if (arg1->function != 0) {
        void *old;
        __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(D_0042C880));
        arg1->function(arg1->argument);
        __asm__ volatile("move $28, %0" : : "r"(old));
    }
    __asm__ volatile("sync\n\tei");
}
