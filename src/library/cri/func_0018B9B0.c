#include "common.h"

typedef struct Object {
    u8 pad_00[0x294];
    s32 unknown_294;
} Object;

void func_0018B9D8();
void func_0018BAD0();

void func_0018B9B0(Object *arg0)
{
    if (arg0->unknown_294 == 1) {
        func_0018B9D8();
        return;
    }
    func_0018BAD0();
}
