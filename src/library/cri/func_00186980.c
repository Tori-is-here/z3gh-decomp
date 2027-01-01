#include "common.h"

typedef struct Object {
    u8 pad_00[0x1D0];
    s32 unknown_1D0;
    u8 pad_1D4[0x10];
    s32 unknown_1E4;
    s32 unknown_1E8;
    s32 unknown_1EC;
    s32 unknown_1F0;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
void func_00186A00(void *);
void func_001866C0(void *);
void func_00183158(void *);

extern s32 D_0041D5C0;

void func_00186980(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D5C0);
        return;
    }
    func_00186A00(arg0);
    arg0->unknown_1D0 = arg1;
    arg0->unknown_1E4 = 2;
    arg0->unknown_1E8 = 0;
    arg0->unknown_1EC = 0;
    arg0->unknown_1F0 = 0;
    func_001866C0(arg0);
    func_00183158(arg0);
}
