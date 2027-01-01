#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
    u8 pad_50[0x28];
    s32 unknown_78;
} Object;

void func_0016B0C0(s32);
void func_00186A00(void *);
s32 func_00188190();
void func_0018AA88(void *, s32);
void func_0018B740(s32 *);
extern s32 D_0041D610;

void func_00186A98(Object *arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041D610);
        return;
    }
    func_00186A00(arg0);
    func_0018AA88(arg0, 0);
    arg0->unknown_78 = 0;
    func_0016B0C0(arg0->unknown_4C);
}
