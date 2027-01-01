#include "common.h"

typedef struct Inner {
    s32 pad_00[2];
    s32 unknown_08;
    s32 unknown_0C;
} Inner;

typedef struct Object {
    u8 pad_00[0xC];
    Inner unknown_0C;
    u8 pad_1C[0x94];
    void *unknown_B0;
    s32 unknown_B4;
    u8 pad_B8[0xDC];
    void *unknown_194;
    s32 unknown_198;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00188DF0(s32, s32);
void *func_00184938(Object *, s32);
s32 func_00189848(Inner *);
void func_00184AD8(Object *);

extern const char D_0041CF20[];
extern const char D_0041CF48[];

s32 func_00184480(Object *arg0)
{
    Inner *inner = &arg0->unknown_0C;
    s32 size = func_00188DF0(inner->unknown_08, inner->unknown_0C);
    void *buffer = func_00184938(arg0, size);
    void *extra;

    if (buffer == NULL) {
        func_0018B740(D_0041CF20);
        func_00184AD8(arg0);
        return -1;
    }
    arg0->unknown_B0 = buffer;
    arg0->unknown_B4 = size;
    if (func_00189848(inner) == 1) {
        extra = func_00184938(arg0, 0x20000);
        if (extra == NULL) {
            func_0018B740(D_0041CF48);
            func_00184AD8(arg0);
            return -1;
        }
        arg0->unknown_194 = extra;
        arg0->unknown_198 = 0x20000;
    } else {
        arg0->unknown_194 = NULL;
        arg0->unknown_198 = 0;
    }
    return 0;
}
