#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s16 unknown_0C;
    s16 unknown_0E;
} Object;

typedef struct Result {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    void *unknown_0C;
    void *unknown_10;
    s32 unknown_14;
} Result;

void func_001854E8(Object *arg0, Result *arg1)
{
    arg1->unknown_00 = arg0->unknown_08;
    arg1->unknown_04 = arg0->unknown_00;
    arg1->unknown_10 = (void *)arg0->unknown_0C;
    arg1->unknown_14 = arg0->unknown_0C;
    arg1->unknown_0C = (void *)arg0->unknown_0E;
    arg1->unknown_08 = arg0->unknown_04;
}
