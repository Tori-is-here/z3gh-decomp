#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_0019DDF8(s32, s32);
s32 func_00188190(Object *);

extern const char D_0041D790[];

s32 func_00187C48(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0)
        return func_0018B740(D_0041D790, 6, arg1);
    /* Called without all its arguments: the others are still in their registers. */
    return func_0019DDF8(arg0->unknown_40, 6);
}
