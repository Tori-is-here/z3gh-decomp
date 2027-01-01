#include "common.h"

extern void *D_003DEAE4[];

s32 func_0019BF18(void *);
s32 func_00191D58(void *, u32);
s32 func_0019BF38(void);
void *func_0019BF78(void *, s32);

void *func_0019BE80(void *arg0, s32 arg1)
{
    s32 index;
    void **table = D_003DEAE4;

    if (func_0019BF18(arg0) != 0) {
        func_00191D58(NULL, 0xFF000203);
        return NULL;
    }
    index = func_0019BF38();
    if (index == -1)
        return NULL;
    return table[index] = func_0019BF78(arg0, arg1);
}
