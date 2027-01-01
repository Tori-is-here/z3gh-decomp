#include "common.h"

typedef struct Object {
    u8 pad_00[0xA0];
    s16 unknown_A0;
    s16 unknown_A2;
    s16 unknown_A4;
} Object;

s32 strlen_001284F0(const char *);
s32 func_00151820(const char *, s32, s16 *, s16 *, s16 *);

void func_00152388(Object *arg0, const char *arg1)
{
    s16 first;
    s16 second;
    s16 third;

    func_00151820(arg1, strlen_001284F0(arg1), &first, &second, &third);
    arg0->unknown_A0 = first;
    arg0->unknown_A2 = second;
    arg0->unknown_A4 = third;
}
