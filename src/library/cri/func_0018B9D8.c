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
s32 func_0018AF90(void *);
s32 func_00186590(void *);
void func_00186B00(void *, s8);
s32 func_0018FEE8(s32);
s32 func_0018B740(s32, ...);
void func_0018B068(void *, s32);

extern s32 D_0041E750;

void func_0018B9D8(Object *arg0)
{
    s32 temp_s0;
    s32 temp_v1;
    void **temp_a0;
    void *temp_s2;

    temp_s2 = (u8 *)arg0 + 0x294;
    temp_s0 = func_0019DDB8(arg0->unknown_40);
    temp_v1 = func_0018AF90(temp_s2);
    if (temp_s0 != 3) {
        return;
    }
    if (temp_v1 != 2) {
        temp_a0 = (*(void ***)((u8 *)temp_s2 + 0xC));
        if ((*(s32(**)(void **, s32))((u8 *)*temp_a0 + 0x24))(temp_a0, 1) != 0) {
            return;
        }
    }
    func_00186590(arg0);
    if (arg0->unknown_76 == 0) {
        func_00186B00(arg0, 0);
    }
    if (!((arg0->unknown_74 != 1) || (func_0018FEE8(arg0->unknown_40) == 0))) {
        func_0018B740((s32)&D_0041E750);
    }
    if (arg0->unknown_76 == 0) {
        func_0018B068(temp_s2, 0);
        return;
    }
}
