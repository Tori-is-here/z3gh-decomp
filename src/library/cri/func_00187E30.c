#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00188190(Object *);
s32 func_0019DDF8(s32);

extern const char D_0041D888[];

s32 func_00187E30(Object *arg0, s32 arg1, s32 arg2)
{
    if (func_00188190(arg0) == 0)
        return func_0018B740(D_0041D888, arg2, arg1 != 1);
    /* Called without all its arguments: the others are still in their registers. */
    return func_0019DDF8(arg0->unknown_40);
}
