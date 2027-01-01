#include "common.h"

s32 disable_interrupts(void);
void enable_interrupts(void);
void func_00114C10(u32);

s32 func_00114F00(void)
{
    s32 enabled = disable_interrupts();
    u32 mode = *(volatile u32 *)0x10001010;

    if ((mode & 0x80) == 0) {
        if (enabled)
            enable_interrupts();
        return 0;
    }
    func_00114C10(mode & 0xFFFFF37F);
    if (enabled)
        enable_interrupts();
    return 1;
}
