#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    u8 pad_0C[0x34];
    void *unknown_40;
    u8 pad_44[0x17C];
    s32 unknown_1C0;
} Object;

s32 func_0018B6F0(void);
s32 func_0018BB58(Object *);
void func_0018B710(s32);
void func_0018B9B0(Object *);
s32 func_0019DDB8(void *);
void func_0018B998(Object *);

void func_0018B8D8(Object *arg0)
{
    void *handle = arg0->unknown_40;
    s32 state;

    if (arg0->unknown_1C0 == 1) {
        s32 lock = func_0018B6F0();
        if (func_0018BB58(arg0) == 1)
            arg0->unknown_1C0 = 0;
        func_0018B710(lock);
    }
    func_0018B9B0(arg0);
    state = func_0019DDB8(handle);
    if (state == 4 || state == 6) {
        arg0->unknown_08 = 2;
        func_0018B998(arg0);
    }
}
