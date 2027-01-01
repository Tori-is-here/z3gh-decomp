#include "common.h"

typedef struct Object {
    u8 pad_00[0x64];
    s32 unknown_64;
} Object;

void func_0018B870();

void func_0018B848(Object *arg0)
{
    if (arg0->unknown_64 == 1) {
        func_0018B870();
    }
}
