#include "common.h"

void func_00121570(u64 *, void *);
s32 func_00121498(void *);
s32 *func_00121630(s32 *, s32 *, s32 *);

void dpsub(u64 arg0, u64 arg1)
{
    s32 stack[28];

    (*(u64 *)((u8 *)stack + 0x60)) = arg0;
    (*(u64 *)((u8 *)stack + 0x68)) = arg1;
    func_00121570(&stack[24], stack);
    func_00121570(&stack[26], &stack[8]);
    stack[9] ^= 1;
    func_00121498(func_00121630(stack, &stack[8], &stack[16]));
}
