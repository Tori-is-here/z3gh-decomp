#include "common.h"

void func_00171658(const void *, void *, u64);
u32 strlen_001284F0(const char *);
char *func_00128628(char *, const char *, s32);

extern const char D_0041C4E0[];

void func_00171768(const char *arg0, char *arg1, char *arg2, u64 arg3)
{
    s32 size = arg3;

    func_00171658(arg0, arg2, arg3);
    func_00128628(arg2, D_0041C4E0, size - strlen_001284F0(arg2) - 1);
    func_00171658(arg1, arg2 + strlen_001284F0(arg2), 4 - strlen_001284F0(arg2));
}
