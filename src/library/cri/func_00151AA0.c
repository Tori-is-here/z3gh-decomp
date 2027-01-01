#include "common.h"

void func_00151800();
void func_00162D28();
void memset(s32 *, s32, s32);
extern s32 D_003B78A8;

void func_00151AA0(void)
{
    func_00162D28();
    func_00151800();
    memset(&D_003B78A8, 0, 0xF40);
}
