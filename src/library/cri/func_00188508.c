#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00188190(Object *);
s32 func_00194260(s32, s32 *);

extern const char D_0041DAC8[];
extern const char D_0041DB00[];

s32 func_00188508(Object *arg0)
{
    s32 value;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DAC8);
        return 0;
    }
    if (func_00194260(arg0->unknown_40, &value) != 0)
        func_0018B740(D_0041DB00);
    return value;
}
