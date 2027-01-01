#include "common.h"

extern s32 D_003B7884;
extern const s16 D_00417250[];

void func_001517E0(void);

s32 func_00151820(const s8 *arg0, s32 arg1, s16 *arg2, s16 *arg3, s16 *arg4)
{
    s32 i;
    s16 a;
    s16 b;
    s16 c;

    if (D_003B7884 == 0)
        func_001517E0();
    *arg2 = 0;
    *arg3 = 0;
    *arg4 = 0;
    if (arg0 == NULL && arg1 <= 0)
        return 0;
    a = D_00417250[256];
    for (i = 0; i < arg1; i++)
        a = D_00417250[a * D_00417250[arg0[i] + 128] % 1024];
    b = D_00417250[512];
    for (i = 0; i < arg1; i++)
        b = D_00417250[b * D_00417250[arg0[i] + 128] % 1024];
    c = D_00417250[768];
    for (i = 0; i < arg1; i++)
        c = D_00417250[c * D_00417250[arg0[i] + 128] % 1024];
    *arg2 = a;
    *arg3 = b;
    *arg4 = c;
    return 0;
}
