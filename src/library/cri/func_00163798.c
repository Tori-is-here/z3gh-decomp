#include "common.h"

typedef struct Name {
    char text[16];
} Name;

extern Name D_00436AD4[];

s32 strncmp_001287D8(const char *, const char *, u32);

s32 func_00163798(const char *arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i < 32; i++)
        if (strncmp_001287D8(arg0, D_00436AD4[i].text, arg1) == 0)
            return 1;
    return 0;
}
