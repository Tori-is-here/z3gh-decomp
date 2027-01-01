#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    void *unknown_40;
    u8 pad_44[0x30];
    s8 unknown_74;
    u8 pad_75[0x1];
    s8 unknown_76;
} Object;

s32 func_0019DDB8(void *);
s32 func_00186590(void *);
void func_00186B00(void *, s8);
s32 func_0018FEE8(s32);
s32 func_0018B740(s32, ...);

extern s32 D_0041E750;

void func_0018BAD0(Object *arg0)
{
    if (func_0019DDB8(arg0->unknown_40) == 3) {
        func_00186590(arg0);
        if (arg0->unknown_76 == 0) {
            func_00186B00(arg0, 0);
        }
        if ((arg0->unknown_74 == 1) && (func_0018FEE8((s32)arg0->unknown_40) != 0)) {
            func_0018B740((s32)&D_0041E750);
        }
    }
}
