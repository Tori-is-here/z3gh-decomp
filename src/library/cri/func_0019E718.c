#include "common.h"

void func_0019E760(s32);

void func_0019E718(void *arg0, s32 arg1)
{
    (*(s32 *)((u8 *)arg0 + 0)) = 0;
    func_0019E760(arg0 + 4);
    (*(s32 *)((u8 *)arg0 + 0x24)) = arg1;
    (*(s32 *)((u8 *)arg0 + 0x28)) = 1;
}
