#include "common.h"

s32 func_00192138(void *, s32, s32, s32, s32);

void func_0018AC80(void *arg0, s32 arg1)
{
    s32 temp_s2;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = arg0 + 0x294;
    temp_s1 = (*(void **)((u8 *)arg0 + 0x40));
    temp_s2 = (*(s32 *)((u8 *)temp_s0 + 0xC));
    func_00192138(temp_s1, (*(s32 *)((u8 *)temp_s0 + 0x10)) + 0xC0, 0, 0, 0);
    func_00192138(temp_s1, arg1 + 0xC0, temp_s2, 0, 0);
    (*(s32 *)((u8 *)temp_s0 + 0x10)) = arg1;
}
