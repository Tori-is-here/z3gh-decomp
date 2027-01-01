#include "common.h"

void func_0016BC30(s32, s32);
void func_0016BBE8(void);
void func_0016BC00(void);

extern s32 D_0041B6F0;

void func_0016C258(s32 arg0)
{
    if (arg0 == 0) {
        func_0016BC30(arg0, (s32)&D_0041B6F0);
        return;
    }
    func_0016BBE8();
    (*(s8 *)((u8 *)arg0 + 1)) = 0;
    func_0016BC00();
}
