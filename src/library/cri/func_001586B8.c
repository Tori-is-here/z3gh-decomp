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

extern volatile s32 D_003BC538;
extern s32 D_003C3DD8;
extern s32 D_003BC4B4;
extern u8 D_003BC5D0[];
extern u8 D_0042F8F0[];

void func_00158050(void *);
s32 CreateThread(Thread *);
s32 func_0010B3A0(s32, void *);
s32 ChangeThreadPriority(s32, s32);
s32 func_00158658(s32);

void func_001586B8(void)
{
    Thread thread;

    thread.entry = func_00158050;
    thread.stack = D_003BC5D0;
    thread.stack_size = 0x800;
    thread.priority = D_003C3DD8;
    thread.gp = D_0042F8F0;
    D_003BC538 = CreateThread(&thread);
    D_003BC538;
    func_0010B3A0(D_003BC538, NULL);
    if (D_003BC538 != 0) {
        func_00158658(D_003BC538);
        D_003BC538;
    }
    ChangeThreadPriority(D_003BC538, D_003BC4B4);
}
