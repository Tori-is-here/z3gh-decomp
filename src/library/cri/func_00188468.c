#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    void *unknown_40;
} Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
s32 func_0019E048(void *, s32, s32 *);

extern const char D_0041DA68[];
extern const char D_0041DA98[];

s32 func_00188468(Object *arg0)
{
    s32 value;
    s32 result;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DA68);
        return -1;
    }
    func_0019E048(arg0->unknown_40, 15, &value);
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    default:
        func_0018B740(D_0041DA98);
        result = -1;
        break;
    }
    return result;
}
