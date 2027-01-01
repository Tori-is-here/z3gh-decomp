#include "common.h"

extern char D_003CA3D0[];

void func_0016A930(const char *, s32 *);
void func_00169FC8(const char *, char *);
void func_001661B8(s32);
s32 func_001664C8(const char *, s32);
void func_00166530(s32);

s32 func_001693B0(const char *arg0)
{
    s32 info[4];
    s32 file;

    if (arg0 == NULL)
        return 0;
    func_0016A930(arg0, info);
    if (info[1] == 0) {
        func_00169FC8(arg0, D_003CA3D0);
        func_001661B8(0x4200);
        file = func_001664C8(D_003CA3D0, 1);
        func_001661B8(0x4201);
        if (file < 0)
            return 0;
        func_001661B8(0x4300);
        func_00166530(file);
        func_001661B8(0x4301);
    }
    return 1;
}
