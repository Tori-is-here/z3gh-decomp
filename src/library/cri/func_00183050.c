#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    s32 unknown_0C;
} Object;

s32 func_00188DF0(s32, s32);
s32 func_00189848(void *);

s32 func_00183050(Object *arg0)
{
    s32 temp_s1;

    temp_s1 = func_00188DF0(arg0->unknown_08, arg0->unknown_0C);
    return (func_00189848(arg0) == 1) ? (temp_s1 + 0x20000) : temp_s1;
}
