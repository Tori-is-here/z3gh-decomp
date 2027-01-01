#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
} Object;

void func_0016BC30(void *, const char *);

extern const char D_0041B720[];

void func_0016C318(Object *arg0, s32 arg1)
{
    s32 old;
    s32 position;
    s32 size;

    if (arg0 == 0) {
        func_0016BC30(0, D_0041B720);
        return;
    }
    position = arg0->unknown_10;
    old = arg0->unknown_04;
    arg0->unknown_04 = arg1;
    arg0->unknown_0C = (arg0->unknown_08 + arg1 - 1) / arg1;
    arg0->unknown_10 = position * old / arg1;
    arg0->unknown_14 = arg0->unknown_18 * arg1;
}
