#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Object;

void func_00168F38(s32, s32, s32, s32);
void func_00168F58(s32);

void func_0015ED98(Object *arg0)
{
    if (arg0 != NULL) {
        func_00168F38(arg0->unknown_08, arg0->unknown_0C, arg0->unknown_10, arg0->unknown_04);
        func_00168F58(arg0->unknown_00);
    } else {
        func_00168F38(0, 0, 0, 0);
        func_00168F58(0);
    }
}
