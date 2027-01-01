#include "common.h"

typedef struct Inner {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Inner;

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
    u8 pad_B0[0xF8];
    Inner inner;
} Object;

void func_001A44D0(s32, s32, s32);
s32 func_00170710(s32 *, const char *, const char *, s32 *);

extern const char D_0041E200[];
extern const char D_0041E208[];

void func_00189C00(Object *arg0)
{
    Inner *inner = &arg0->inner;
    s32 input[2];
    s32 output[2];
    s32 handle = arg0->unknown_AC;

    if (inner->unknown_04 == 0) {
        func_001A44D0(handle, 0, 0);
        return;
    }
    input[0] = inner->unknown_04;
    input[1] = inner->unknown_08;
    if (func_00170710(input, D_0041E200, D_0041E208, output) == 0) {
        func_001A44D0(handle, 0, 0);
        return;
    }
    func_001A44D0(handle, output[0], output[1]);
}
