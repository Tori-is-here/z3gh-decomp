#include "common.h"

typedef struct Object {
    u8 pad_00[0x964];
    s32 unknown_964;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_001A07E0(s32, s32, s32, s32, s32);

extern s32 (*D_003DEB20)(u8 *, s32);

s32 func_0019C9D0(Object *arg0, s32 *arg1)
{
    s32 temp_s2;
    s32 temp_v0;

    *arg1 = 0;
    if (func_00191F78(arg0) != 0) {
        return func_00191D58(NULL, -0xFFFECA);
    }
    temp_s2 = func_001A07E0((s32)arg0, 6, 0xB, (s32)arg1, 0);
    temp_v0 = *arg1;
    if (temp_v0 != 0) {
        arg0->unknown_964 = 1;
    }
    if (D_003DEB20 != NULL) {
        D_003DEB20(arg0, temp_v0);
    }
    return temp_s2;
}
