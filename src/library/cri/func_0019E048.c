#include "common.h"

typedef struct Object Object;

s32 func_00191F78(Object *);
s32 func_00191D58(void *, u32);
s32 func_0019E0E8(void *, s32);

extern s32 D_003DE8E0[];

s32 func_0019E048(Object *arg0, s32 arg1, s32 *arg2)
{
    if (arg0 == NULL) {
        *arg2 = D_003DE8E0[arg1];
    } else {
        if (func_00191F78(arg0) != 0)
            return func_00191D58(NULL, 0xFF000113);
        *arg2 = func_0019E0E8(arg0, arg1);
    }
    return 0;
}
