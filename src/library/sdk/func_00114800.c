#include "common.h"

extern s32 *D_003A3460;
extern s32 D_003A3F18[];

void func_001147F0(s32, s32);
s32 func_001147B0(void *, const void *, s32);
u32 strlen_001284F0(const char *);

s32 func_00114800(const char *arg0, s32 arg1, const char **arg2)
{
    char *strings;
    s32 *pointers = D_003A3460;
    char *start;
    s32 length;
    s32 i;

    strings = (char *)(pointers + 16);
    start = strings;
    func_001147F0(D_003A3F18[0], D_003A3F18[1]);
    if (arg1 > 15)
        arg1 = 15;
    func_001147B0(pointers, &strings, 4);
    pointers++;
    length = strlen_001284F0(arg0) + 1;
    func_001147B0(strings, arg0, length);
    strings += length;
    for (i = 0; i < arg1; i++) {
        func_001147B0(pointers, &strings, 4);
        pointers++;
        length = strlen_001284F0(arg2[i]) + 1;
        func_001147B0(strings, arg2[i], length);
        strings += length;
    }
    return (s32)start;
}
