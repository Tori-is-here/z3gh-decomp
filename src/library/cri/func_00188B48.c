#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

void func_0018C6F0(s32, s32 *);

s32 func_00188B48(Object *arg0)
{
    s32 stack[4];
    s32 temp_v1;

    temp_v1 = arg0->unknown_44;
    if (temp_v1 == 0) {
        return 0;
    }
    func_0018C6F0(temp_v1, stack);
    return stack[0];
}
