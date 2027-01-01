#include "common.h"

typedef struct Object {
    u8 pad_00[8];
    s32 state;
    u8 pad_0C[0x34];
    void *unknown_40;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00188190(Object *);
void func_00186170(s32);
s32 func_0019DDB8(void *);

extern const char D_0041DA10[];

s32 func_00188230(Object *arg0)
{
    s32 state;

    if (func_00188190(arg0) == 0) {
        func_00186170(-12);
        func_0018B740(D_0041DA10);
        return 0;
    }
    if (arg0->state == 2) {
        state = func_0019DDB8(arg0->unknown_40);
        if (state == 4 || state == 6)
            return 2;
        return state < 0 ? 4 : 1;
    }
    return arg0->state;
}
