#include "common.h"

typedef struct Object {
    u8 pad_00[0x7C];
    s32 unknown_7C;
    s32 unknown_80;
    s32 unknown_84;
} Object;
s32 func_00188190(Object *);
s32 func_0018B740(s32, ...);
s32 func_00187CA8(Object *);
s32 func_0019CA88(s32, s32);
extern s32 D_0041D148;
void func_00185518(Object *arg0)
{
    s32 handle;
    s32 value;
    s32 end;
    s32 position;
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D148);
        return;
    }
    end = arg0->unknown_80;
    position = arg0->unknown_84;
    value = arg0->unknown_7C;
    handle = func_00187CA8(arg0);
    if (position < end) {
        func_0019CA88(handle, value);
        arg0->unknown_84 = arg0->unknown_84 + 1;
        arg0->unknown_80 = arg0->unknown_84;
    }
}
