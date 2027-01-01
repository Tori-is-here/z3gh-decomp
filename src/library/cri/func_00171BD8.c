#include "common.h"

typedef struct Hook {
    s32 (*function)(void *);
    void *argument;
} Hook;

extern Hook D_004392A0[][6];
extern const char D_0041C5C0[];
extern const char D_0041C5E8[];

void func_00171598(const char *);

s32 func_00171BD8(s32 arg0, s32 arg1)
{
    s32 result = 0;
    Hook *hook;

    if (arg1 < 0 || arg1 >= 6)
        func_00171598(D_0041C5C0);
    if (arg0 < 0 || arg1 >= 8)
        func_00171598(D_0041C5E8);
    hook = &D_004392A0[arg0][arg1];
    if (hook->function != NULL)
        result = hook->function(hook->argument);
    return result;
}
