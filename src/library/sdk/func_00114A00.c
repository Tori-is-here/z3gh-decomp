#include "common.h"

s32 func_00114800(void *, s32, void *);
void func_00114918(void);

void func_0010A680(s32, s32);
extern s32 D_003A3460;
extern s32 D_00414FF0;

void func_00114A00(s32 arg0, void *arg1)
{
    func_00114800(&D_00414FF0, arg0, arg1);
    func_00114918();
    func_0010A680(arg0, D_003A3460 + 4);
}
