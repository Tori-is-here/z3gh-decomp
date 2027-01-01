#include "common.h"

typedef struct Object {
    u8 pad_00[0x2D0];
    s16 unknown_2D0;
    s16 unknown_2D2;
    s16 unknown_2D4;
} Object;

s32 strlen_001284F0(const char *);
s32 func_0015B5A0(const char *, s32, s16 *, s16 *, s16 *);

void func_0015D8F8(Object *arg0, const char *arg1)
{
    s16 first;
    s16 second;
    s16 third;

    func_0015B5A0(arg1, strlen_001284F0(arg1), &first, &second, &third);
    arg0->unknown_2D0 = first;
    arg0->unknown_2D2 = second;
    arg0->unknown_2D4 = third;
}
