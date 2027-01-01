#include "common.h"

extern char D_00436950[];

u32 strlen_001284F0(const char *);

void func_00155668(s32 arg0, char *arg1, s32 arg2)
{
    s32 i;
    s32 length;

    for (i = 0; i < 32; i++) {
        arg1[i] = arg0 % 10;
        arg0 /= 10;
        if (arg0 == 0) {
            arg1[i] = 0;
            break;
        }
    }
    length = strlen_001284F0(D_00436950);
    length = length < arg2 - 1 ? length : arg2 - 1;
    for (i = 0; i < length; i++)
        arg1[i] = D_00436950[length - 1 - i];
    arg1[i] = 0;
}
