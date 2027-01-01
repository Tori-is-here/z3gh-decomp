#include "common.h"

extern char D_003CA660[];
extern void (*D_003CA658)(s32, char *);
extern s32 D_003CA65C;

s32 vsprintf(char *, const char *, char *);

void func_0016B640(const char *arg0, ...)
{
    char *list = (char *)__builtin_next_arg(arg0) - 56;

    vsprintf(D_003CA660, arg0, list);
    if (D_003CA658 != NULL)
        D_003CA658(D_003CA65C, D_003CA660);
}
