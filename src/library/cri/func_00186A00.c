#include "common.h"

void func_0016B0C0(s32);
void func_00186170(s32);
void func_0018AF38(void *);
void func_0018B740(s32 *);
void func_0018C470();
void func_0018C848(s32);
s32 func_0019C4F0(s32);
extern s32 D_0041D5F0;

void func_00186A00(void *arg0)
{
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = (*(s32 *)((u8 *)arg0 + 0x40));
    if (temp_s1 == 0) {
        return;
    }
    func_0018C470();
    (*(s32 *)((u8 *)arg0 + 8)) = 0;
    if (func_0019C4F0(temp_s1) != 0) {
        func_00186170(-0x134);
        func_0018B740(&D_0041D5F0);
    }
    func_0018AF38(arg0 + 0x294);
    (*(s32 *)((u8 *)arg0 + 0x2B4)) = 0;
    temp_v0 = (*(s32 *)((u8 *)arg0 + 0x44));
    if (temp_v0 != 0) {
        func_0018C848(temp_v0);
    }
    func_0016B0C0((*(s32 *)((u8 *)arg0 + 0x4C)));
}
