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

extern volatile s32 D_003BC53C;
extern s32 D_003C3DD8;
extern s32 D_003BC4B8;
extern u8 D_003BCDD0[];
extern u8 D_0042F8F0[];
extern const char D_00418410[];

void func_001580A8(void *);
s32 CreateThread(Thread *);
s32 func_0010B3A0(s32, void *);
s32 ChangeThreadPriority(s32, s32);
void format_deci2_debug_output(const char *, ...);

void func_00158760(void *arg0, s32 arg1)
{
    Thread thread;

    thread.entry = func_001580A8;
    if (arg0 == NULL) {
        thread.stack = D_003BCDD0;
        thread.stack_size = 0x1000;
    } else {
        thread.stack = arg0;
        thread.stack_size = arg1;
        format_deci2_debug_output(D_00418410, arg0, arg1);
    }
    thread.priority = D_003C3DD8;
    thread.gp = D_0042F8F0;
    D_003BC53C = CreateThread(&thread);
    D_003BC53C;
    func_0010B3A0(D_003BC53C, NULL);
    ChangeThreadPriority(D_003BC53C, D_003BC4B8);
}
