#include "common.h"

void func_00121570(u64 *, void *);
s32 func_00121D18(void *, void *);

void dpcmp(u64 arg0, u64 arg1)
{
    s32 stack[20];

    (*(u64 *)((u8 *)stack + 0x40)) = arg0;
    (*(u64 *)((u8 *)stack + 0x48)) = arg1;
    func_00121570(&stack[16], stack);
    func_00121570(&stack[18], &stack[8]);
    func_00121D18(stack, &stack[8]);
}
