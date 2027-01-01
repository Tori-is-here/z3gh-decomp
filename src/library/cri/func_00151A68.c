#include "common.h"

void func_001517E0();
void func_00162D00();
void memset(s32 *, s32, s32);
extern s32 D_003B78A8;

void func_00151A68(void)
{
    func_00162D00();
    func_001517E0();
    memset(&D_003B78A8, 0, 0xF40);
}
