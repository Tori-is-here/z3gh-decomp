#include "common.h"

typedef struct Object {
    u8 pad_00[0x148];
    s64 unknown_148;
    s64 unknown_150;
} Object;

typedef struct Object2 {
    s64 unknown_00;
    s64 unknown_08;
} Object2;

void func_001A09F0(Object *arg0, Object2 *arg1)
{
    arg0->unknown_148 = (s64)arg1->unknown_00;
    arg0->unknown_150 = (s64)arg1->unknown_08;
}
