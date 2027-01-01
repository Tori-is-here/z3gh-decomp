#include "common.h"

extern s32 D_003BC4A8;

void func_00158E10(void);
void func_00159150(void);

extern s32 D_003BC4A4;
extern volatile s32 D_003BC548;
extern s32 D_003C3DD8;

void func_00158D28(void);
void func_00158EE0(void);
void func_00159080(void);
void func_00158FB0(void);
void func_00159220(void);
s32 ChangeThreadPriority(s32, s32);
void func_00171AE0(s32, s32);
void func_00171AF8(s32, s32);
void func_00171E28(void);

void func_00159940(void)
{
    if (--D_003BC4A4 != 0)
        return;
    func_00158D28();
    func_00158E10();
    func_00158EE0();
    func_00159080();
    func_00158FB0();
    func_00159150();
    func_00159220();
    ChangeThreadPriority(D_003BC548, D_003C3DD8);
    func_00171AE0(0, 0);
    func_00171AF8(0, 0);
    D_003BC4A8 = 0;
    func_00171E28();
}
