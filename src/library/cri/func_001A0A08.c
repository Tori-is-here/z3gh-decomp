#include "common.h"

typedef struct Object {
    u8 pad_00[0x158];
    s64 unknown_158;
    s64 unknown_160;
} Object;

typedef struct Object2 {
    s64 unknown_00;
    s64 unknown_08;
} Object2;

void func_001A0A08(Object *arg0, Object2 *arg1)
{
    arg0->unknown_158 = (s64)arg1->unknown_00;
    arg0->unknown_160 = (s64)arg1->unknown_08;
}
