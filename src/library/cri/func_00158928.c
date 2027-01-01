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

extern volatile s32 D_003BC54C;
extern s32 D_003C3DD8;
extern s32 D_003BC4C8;
extern u8 D_003BFDD0[];
extern u8 D_0042F8F0[];

void func_00158328(void *);
s32 CreateThread(Thread *);
s32 func_0010B3A0(s32, void *);
s32 ChangeThreadPriority(s32, s32);
s32 func_00158658(s32);

void func_00158928(void)
{
    Thread thread;

    thread.entry = func_00158328;
    thread.stack = D_003BFDD0;
    thread.stack_size = 0x2000;
    thread.priority = D_003C3DD8;
    thread.gp = D_0042F8F0;
    D_003BC54C = CreateThread(&thread);
    D_003BC54C;
    func_0010B3A0(D_003BC54C, NULL);
    ChangeThreadPriority(D_003BC54C, D_003BC4C8);
    func_00158658(D_003BC54C);
    D_003BC54C;
}
