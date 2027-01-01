#include "common.h"

void func_00186170(s32);
void func_0018B740(s32 *);
s32 func_0019C370();
extern s32 D_0041CCD8;

void func_00183D80(void)
{
    if (func_0019C370() != 0) {
        func_00186170(-0x132);
        func_0018B740(&D_0041CCD8);
    }
}
