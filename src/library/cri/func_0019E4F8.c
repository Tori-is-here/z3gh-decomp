#include "common.h"

typedef struct Pair3 {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Pair3;

void func_0019E4F8(volatile Pair3 *arg0, s32 arg1)
{
    arg0->unknown_00 = 0;
    arg0->unknown_08 = arg1;
    arg0->unknown_04 = 0;
}
