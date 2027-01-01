#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 *unknown_08;
    u32 unknown_0C;
} Object;

s32 func_0016A980(s32, s32 *, u32, s32);

void func_0015F080(Object *arg0)
{
    {
        s32 result;
        if (arg0 != 0) {
            func_0016A980(arg0->unknown_00, arg0->unknown_08, arg0->unknown_0C, arg0->unknown_04);
            result = 0;
        } else {
            {
                s32 result = func_0016A980(arg0, 0, 0, 0);
            }
        }
        return;
    }
}
