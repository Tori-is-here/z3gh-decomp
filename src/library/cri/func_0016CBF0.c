#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s32 unknown_28;
} Object;

void func_0016C4E0(const char *);

extern const char D_0041BC40[];
extern const char D_0041BC68[];

void func_0016CBF0(Object *arg0, s32 arg1, s32 arg2)
{
    if (arg0 == NULL) {
        func_0016C4E0(D_0041BC40);
        return;
    }
    if (arg1 < -127 || arg1 > 127 || arg2 < -127 || arg2 > 127) {
        func_0016C4E0(D_0041BC68);
        return;
    }
    arg0->unknown_1C = (arg1 + 127) < 0 ? -(arg1 + 127) : (arg1 + 127);
    arg0->unknown_20 = (arg1 - 127) < 0 ? -(arg1 - 127) : (arg1 - 127);
    arg0->unknown_24 = (arg2 + 127) < 0 ? -(arg2 + 127) : (arg2 + 127);
    arg0->unknown_28 = (arg2 - 127) < 0 ? -(arg2 - 127) : (arg2 - 127);
}
