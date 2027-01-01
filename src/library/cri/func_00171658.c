#include "common.h"

extern char D_00439280[];

u32 strlen_001284F0(const char *);

void func_00171658(s64 arg0, char *arg1, s64 arg2)
{
    s64 i;
    s64 j;
    s64 length;

    for (i = 0; i < 32; i++) {
        arg1[i] = arg0 % 10;
        arg0 /= 10;
        if (arg0 == 0) {
            arg1[i] = 0;
            break;
        }
    }
    length = strlen_001284F0(D_00439280);
    length = length < arg2 - 1 ? length : arg2 - 1;
    for (i = 0; i < length; i++)
        arg1[i] = D_00439280[length - 1 - i];
    arg1[i] = 0;
}
