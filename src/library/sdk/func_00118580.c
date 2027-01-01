#include "common.h"

extern void (*D_00430988)(s32);
extern s32 D_0043098C;
extern s32 D_00430990;
extern s32 D_003A47A4;

void func_00118580(void)
{
    s32 old;

    if (D_00430988 != 0 && D_003A47A4 == 0) {
        __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(D_0043098C));
        D_00430988(D_00430990);
        __asm__ volatile("move $28, %0" : : "r"(old));
    }
}
