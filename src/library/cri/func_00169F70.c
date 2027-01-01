#include "common.h"

typedef struct Tag {
    char text[4];
} Tag;

extern const char D_0041B1A8[];

void *memset(void *, s32, u32);
s32 strcmp_00128290(const char *, const char *);

s32 func_00169F70(const char *arg0)
{
    char text[6];

    memset(text, 0, 6);
    *(Tag *)text = *(const Tag *)arg0;
    text[5] = 0;
    return strcmp_00128290(text, D_0041B1A8) == 0;
}
