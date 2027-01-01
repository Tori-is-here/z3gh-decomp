#include "common.h"

s32 func_0010A310(s32);
s32 func_0010A300(s32);

s32 func_00114698(void)
{
    s32 stack[4];

    func_0010A310(stack);
    (*(u32 *)((u8 *)stack + 0x4)) = (stack[0] & 0xFFFF1FFF) | 0x2000;
    func_0010A300(&stack[1]);
    func_0010A310(&stack[1]);
    func_0010A300(stack);
    return (((*(u32 *)((u8 *)stack + 0x4)) >> 0xD) & 7) == 0;
}
