#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 frames;
    u8 pad_14[0x10];
    s32 kind;
} Object;

extern s32 D_003DD218;

void func_00182DD0(Object *, s32 *, s32 *, s32 *, s32 *);
s32 func_00182F20(s32);

void func_00182E20(Object *arg0, s32 *arg1, s32 *arg2)
{
    s32 width;
    s32 height;
    s32 a;
    s32 b;
    s32 frames;
    s32 kind;
    s32 total;
    s32 wide;
    s32 tall;

    if (D_003DD218 != 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    frames = arg0->frames;
    func_00182DD0(arg0, &width, &height, &a, &b);
    kind = func_00182F20(arg0->kind);
    *arg1 = width * height * 9 / 2 + 0x86910;
    wide = width / 16;
    tall = height / 16;
    switch (kind) {
    case 2:
        total = frames * (wide * tall * 1024 + 64);
        break;
    default:
        total = frames * (wide * tall * 384 + 64);
        break;
    }
    *arg2 = total;
}
