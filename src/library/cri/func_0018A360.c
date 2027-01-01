#include "common.h"

typedef struct Object {
    u8 pad_00[0x50];
    s32 unknown_50;
    s32 unknown_54;
} Object;

s32 func_00185878();
s32 func_00188E28(void *);
void func_001A4420(s32, s32);

void func_0018A360(Object *arg0)
{
    s32 temp_v0;

    if (arg0->unknown_50 == 0) {
        temp_v0 = func_00185878();
        if (temp_v0 != -1) {
            arg0->unknown_54 = temp_v0;
        } else {
            arg0->unknown_54 = 0x11;
        }
    }
    func_001A4420(func_00188E28(arg0), arg0->unknown_54);
}
