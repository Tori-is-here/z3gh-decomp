#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    void *unknown_40;
} Object;

s32 func_00188190(Object *);
void func_0018B740(const char *);

extern const char D_0041DB58[];
extern const char D_0041DB88[];

s32 func_0019EC68(void *, s32 *, s32 *);
s32 func_00186170(s32);

void func_001885F8(Object *arg0, s32 *arg1, s32 *arg2)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DB58);
        *arg1 = 0;
        *arg2 = 1;
        return;
    }
    if (func_0019EC68(arg0->unknown_40, arg1, arg2) != 0) {
        func_00186170(-309);
        func_0018B740(D_0041DB88);
        *arg1 = 0;
        *arg2 = 1;
    }
    if (*arg1 < 0) {
        *arg1 = 0;
        *arg2 = 1;
    }
}
