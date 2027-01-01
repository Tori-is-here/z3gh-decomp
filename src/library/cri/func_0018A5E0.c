#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
    u8 pad_44[0x8];
    s32 unknown_4C;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_0016B5B0(s32);
s32 func_00188190(Object *);

extern const char D_0041D790[];
extern const char D_0041E468[];

s32 func_0018A5E0(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0)
        return func_0018B740(D_0041E468, arg1);
    /* Called without all its arguments: the others are still in their registers. */
    return func_0016B5B0(arg0->unknown_4C);
}
