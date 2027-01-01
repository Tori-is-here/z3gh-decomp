#include "common.h"

typedef struct Hook {
    void (*function)(void *, char *);
    void *argument;
} Hook;

extern char D_003D9B40[];
extern Hook D_00439470;

void *memset(void *, s32, u32);
s32 vsprintf(char *, const char *, char *);

void func_001714F0(const char *arg0, ...)
{
    memset(D_003D9B40, 0, 0x80);
    vsprintf(D_003D9B40, arg0, (char *)__builtin_next_arg(arg0) - 56);
    if (D_00439470.function != NULL)
        D_00439470.function(D_00439470.argument, D_003D9B40);
}
