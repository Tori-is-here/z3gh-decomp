#include "common.h"

void func_001661B8(s32);
s64 func_00166398(s32, s32, s32);
s32 func_001664C8(const char *, s32);
s32 func_00166530(s32);
s32 func_00166588(s32, void *, s32);
void func_00169FC8(const char *, char *);
void *memset(void *, s32, u32);

s32 func_0016A388(const char *arg0, void *arg1)
{
    char name[256];
    s32 file;
    s64 size;
    s32 position;
    s32 result;

    memset(name, 0, 256);
    func_00169FC8(arg0, name);
    func_001661B8(0x6000);
    file = func_001664C8(name, 1);
    func_001661B8(0x6001);
    if (file < 0)
        return 0;
    func_001661B8(0x6100);
    size = func_00166398(file, 0, 2);
    func_001661B8(0x6101);
    if (size < 0)
        return 0;
    func_001661B8(0x6200);
    position = func_00166398(file, 0, 0);
    func_001661B8(0x6201);
    if (position < 0)
        return 0;
    if (size > 4096)
        size = 4096;
    func_001661B8(0x6300);
    result = func_00166588(file, arg1, size);
    func_001661B8(0x6301);
    if (result < 0) {
        func_001661B8(0x6500);
        func_00166530(file);
        func_001661B8(0x6501);
        return 0;
    }
    func_001661B8(0x6400);
    func_00166530(file);
    func_001661B8(0x6401);
    return 1;
}
