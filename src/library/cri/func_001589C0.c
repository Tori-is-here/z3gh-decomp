#include "common.h"

typedef struct Thread {
    s32 status;
    void (*entry)(void *);
    void *stack;
    s32 stack_size;
    void *gp;
    s32 priority;
    s32 current;
    u32 attributes;
    u32 option;
} Thread;

extern volatile s32 D_003BC550;
extern s32 D_003C3DD8;
extern s32 D_003BC4CC;
extern volatile s32 D_003BC54C;

s32 func_00158658(s32);

extern u8 D_003C1DD0[];
extern u8 D_0042F8F0[];
extern const char D_00418450[];

void func_00158460(void *);
s32 CreateThread(Thread *);
s32 func_0010B3A0(s32, void *);
s32 ChangeThreadPriority(s32, s32);
void format_deci2_debug_output(const char *, ...);

s32 func_001589C0(void *arg0, s32 arg1)
{
    Thread thread;

    thread.entry = func_00158460;
    if (arg0 == NULL) {
        thread.stack = D_003C1DD0;
        thread.stack_size = 0x2000;
    } else {
        thread.stack = arg0;
        thread.stack_size = arg1;
        format_deci2_debug_output(D_00418450, arg0, arg1);
    }
    thread.priority = D_003C3DD8;
    thread.gp = D_0042F8F0;
    D_003BC550 = CreateThread(&thread);
    D_003BC550;
    func_0010B3A0(D_003BC550, NULL);
    ChangeThreadPriority(D_003BC550, D_003BC4CC);
    func_00158658(D_003BC550);
    return D_003BC54C;
}
