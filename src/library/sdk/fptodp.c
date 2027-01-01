#include "common.h"

void func_001213C8(u32 *, void *);
void func_00121FE0(s32, s32, s32, s64);

void fptodp(f32 fparg0)
{
    s32 stack[8];

    (*(f32 *)((u8 *)stack + 0x10)) = fparg0;
    func_001213C8((u32 *)&stack[4], stack);
    func_00121FE0(stack[0], stack[1], stack[2], (s64)(*(u32 *)((u8 *)stack + 0xC)) << 0x1E);
}
