#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    u8 pad_4C[0x28A];
    s8 unknown_2D6;
    char name[16];
} Object;

char *strncpy_00128990(char *, const char *, u32);
s32 memcmp(const void *, const void *, u32);
void *memset(void *, s32, u32);

void func_0015D790(Object *arg0, const char *arg1)
{
    if (arg0->unknown_2D6 != 1) {
        arg0->unknown_2D6 = 1;
        arg0->unknown_48 += 0x24;
    }
    memset(arg0->name, 0, 16);
    strncpy_00128990(arg0->name, arg1, 16);
}
