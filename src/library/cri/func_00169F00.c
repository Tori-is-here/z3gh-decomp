#include "common.h"

typedef struct Tag {
    char text[4];
} Tag;

extern const char D_0041B1A8[];

void *memset(void *, s32, u32);
s32 strcmp_00128290(const char *, const char *);

extern char D_003CA620[];
extern char D_003CA518[];
extern const char D_0041B1B0[];
char *strcpy_001283D8(char *, const char *);
char *func_00128160(char *, const char *);
u32 strlen_001284F0(const char *);

s32 func_00169F00(const char *arg0)
{
    u32 i;
    u32 size = strlen_001284F0(arg0);

    if (size > 16)
        size = 16;
    for (i = 0; i < size; i++)
        if (arg0[i] == 0x3A)
            return 1;
    return 0;
}

s32 func_00169F70(const char *arg0)
{
    char text[6];

    memset(text, 0, 6);
    *(Tag *)text = *(const Tag *)arg0;
    text[5] = 0;
    return strcmp_00128290(text, D_0041B1A8) == 0;
}

void func_00169FC8(const char *arg0, char *arg1)
{
    s32 i;
    s32 length;
    s32 last;
    arg1[0] = 0;
    if (func_00169F00(arg0) == 0) {
        strcpy_001283D8(arg1, D_003CA620);
    }
    if (func_00169F70(arg1) == 1) {
        func_00128160(arg1, D_003CA518);
        last = D_003CA518[strlen_001284F0(D_003CA518) - 1];
        if (last != 92 && last != 47 && last != 0 && arg0[0] != 92 && arg0[0] != 47) {
            func_00128160(arg1, D_0041B1B0);
        }
    }
    func_00128160(arg1, arg0);
    length = strlen_001284F0(arg1);
    for (i = 0; i < length; i++) {
        if (arg1[i] == 92)
            arg1[i] = 47;
    }
}
