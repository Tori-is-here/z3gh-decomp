#include "common.h"

typedef struct Object {
    u8 pad_00[0x168];
    s64 unknown_168;
    s64 unknown_170;
} Object;

typedef struct Object2 {
    s64 unknown_00;
    s64 unknown_08;
} Object2;

void func_001A0A20(Object *arg0, Object2 *arg1)
{
    arg0->unknown_168 = (s64)arg1->unknown_00;
    arg0->unknown_170 = (s64)arg1->unknown_08;
}
