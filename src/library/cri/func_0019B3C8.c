#include "common.h"

typedef struct Part {
    u8 pad_00[0x14];
    s32 second;
    s32 first;
} Part;

typedef struct Object {
    u8 pad_000[0x9A0];
    Part part;
} Object;

s32 func_0019E0E8(Object *, s32);
s32 func_001A6418(void);
void func_0019DF20(Object *, s32, s32);

void func_0019B3C8(Object *arg0)
{
    Part *part = &arg0->part;
    s32 result;
    u32 mode;

    if (part->first != 1) {
        mode = 0;
    } else {
        mode = 1;
    }
    if (part->second == 1) {
        mode |= 2;
    }
    switch (mode) {
    case 2:
        result = 2;
        break;
    case 1:
        result = 1;
        break;
    case 3:
        result = func_0019E0E8(arg0, 25);
        if (result == 0) {
            if (func_001A6418() != 0) {
                result = 3;
            } else if (func_0019E0E8(arg0, 72) == 0) {
                result = 3;
            }
        }
        break;
    default:
        result = 3;
        break;
    }
    func_0019DF20(arg0, 25, result);
}
