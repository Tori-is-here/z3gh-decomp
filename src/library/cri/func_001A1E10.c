#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Object;

void func_001A1E10(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_00 = 1;
    arg0->unknown_04 = arg1;
    arg0->unknown_08 = arg2;
}
