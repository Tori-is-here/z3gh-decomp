#include "common.h"

void func_0017CD68(s32, s32, u32);
void func_0017ED88(void *);
void func_0017F0B8(void *);
void func_0017F0D0(void *);
void func_0017F0F8(void *);

extern s32 func_0017CF40;

s32 func_0017F020(s32 arg0)
{
    func_0017CD68(arg0, 0, 0x35U);
    (*(s32 *)((u8 *)arg0 + 0)) = 2;
    func_0017ED88(arg0 + 4);
    (*(s32 *)((u8 *)arg0 + 0x10)) = 2;
    func_0017F0B8(arg0 + 0x14);
    func_0017F0D0(arg0 + 0x20);
    func_0017F0D0(arg0 + 0x40);
    func_0017F0D0(arg0 + 0x60);
    func_0017F0D0(arg0 + 0x80);
    func_0017F0F8(arg0 + 0xA0);
    (*(s32 *)((u8 *)arg0 + 0xC0)) = 0;
    (*(s32 *)((u8 *)arg0 + 0xC8)) = 0;
    (*(s32 *)((u8 *)arg0 + 0xCC)) = 0;
    (*(s32 **)((u8 *)arg0 + 0xC4)) = &func_0017CF40;
    (*(s32 *)((u8 *)arg0 + 0xD0)) = 0;
    return arg0;
}
