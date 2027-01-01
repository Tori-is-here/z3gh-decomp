#include "common.h"

typedef struct Alarm {
    u8 pad_00[0xC];
    void *argument;
} Alarm;

extern void (*D_00430884)(void *);
extern void *D_00430880;

void func_00116690(Alarm *arg0)
{
    if (D_00430884 != 0) {
        void *old;
        __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(D_00430880));
        D_00430884(arg0->argument);
        __asm__ volatile("move $28, %0" : : "r"(old));
    }
    __asm__ volatile("sync\n\tei");
}
