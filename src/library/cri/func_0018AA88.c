#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    void *unknown_40;
    u8 pad_44[0x30];
    s8 active;
    s8 previous;
} Object;

s32 func_00188190(Object *);
void func_0018B740(const char *, ...);

extern const char D_0041E650[];
extern const char D_0041E680[];

s32 func_0018FEE8(void *);

void func_0018AA88(Object *arg0, s32 arg1)
{
    s32 p;
    s8 active;
    void *q;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041E650);
        return;
    }
    active = arg0->active;
    p = active;
    q = arg0->unknown_40;
    if (p == 1 && arg1 == 0)
        arg0->previous = p;
    {
        s8 *m = &arg0->active;
        p = *m;
    }
    if (p == 0 && arg1 == 1) {
        if (func_0018FEE8(q) != 0)
            func_0018B740(D_0041E680);
    }
    arg0->active = arg1;
}
