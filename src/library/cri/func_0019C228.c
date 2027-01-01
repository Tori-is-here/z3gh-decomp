#include "common.h"

void func_0017CD68(s32, s32, u32);
void func_001A0050(u8 *);

void func_0019C228(s32 arg0)
{
    s32 i;
    func_0017CD68(arg0, 0, 0x30);
    for (i = 0; i < 5; i++) {
        func_001A0050((u8 *)((u8 *)(arg0) + i * 0x20));
    }
    func_001A0050(arg0 + 0xA0);
}
