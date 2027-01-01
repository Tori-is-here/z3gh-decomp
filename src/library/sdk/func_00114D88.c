#include "common.h"

typedef struct Pool {
    s64 unknown_00;
    s32 handler;
    s32 unknown_0C;
    volatile s32 used;
} Pool;

extern Pool D_003A46C8;

s32 disable_interrupts(void);
s32 enable_interrupts(void);
s32 RemoveIntcHandler(s32, s32);
void func_0010AD40(s32);
void func_00114C10(s32);
void func_00114C00(s32);

s32 func_00114D88(void)
{
    s32 enabled;

    if (D_003A46C8.handler < 0)
        return 0x80008001;
    if (D_003A46C8.used != 0)
        return 0x80000010;
    enabled = disable_interrupts();
    if (RemoveIntcHandler(11, D_003A46C8.handler) == 0) {
        func_0010AD40(11);
        func_00114C10(0xC00);
        func_00114C00(0);
    }
    D_003A46C8.unknown_00 = 0;
    D_003A46C8.handler = -1;
    if (enabled)
        enable_interrupts();
    return 0;
}
