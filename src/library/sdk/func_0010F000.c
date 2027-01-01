#include "common.h"

register void *saved_gp __asm__("$28");
s32 disable_interrupts(void);
s32 enable_interrupts(void);

typedef struct Handler {
    void *function;
    s32 argument;
} Handler;

extern s32 D_003A30BC;
extern Handler D_0042C840;
extern void *D_0042C880;

s32 _sceFsWaitS(s32);
void func_0010F0E8(void);
void func_0010EFF0(void);

void *func_0010F000(void *arg0, s32 arg1)
{
    s32 enabled;
    void *old;
    Handler *handler = &D_0042C840;

    _sceFsWaitS(27);
    if (D_003A30BC == 0)
        func_0010F0E8();
    enabled = disable_interrupts();
    old = handler->function;
    D_0042C840.argument = arg1;
    D_0042C840.function = arg0;
    D_0042C880 = saved_gp;
    if (enabled != 0)
        enable_interrupts();
    func_0010EFF0();
    return old;
}
