#include "common.h"

extern char D_00436CD0[];

s32 strlen_001284F0(const char *);
void *memcpy(void *, const void *, u32);

void func_00163BB8(char *arg0)
{
    s32 temp = strlen_001284F0(D_00436CD0);

    if (!D_00436CD0[0]) {
        arg0[0] = 0;
    } else {
        memcpy(arg0, D_00436CD0, temp + 1);
    }
}
