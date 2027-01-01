#include "common.h"

extern char D_003CA518[];
extern const char D_0041B1B0[];

char *strcpy_001283D8(char *, const char *);
void *memcpy(void *, const void *, u32);

void func_0016AB60(const char *arg0)
{
    if (arg0 == NULL) {
        D_003CA518[0] = 0;
        return;
    }
    if (arg0[0] != 0x2F && arg0[0] != 0x5C)
        memcpy(D_003CA518, D_0041B1B0, 2);
    else
        D_003CA518[0] = 0;
    strcpy_001283D8(D_003CA518, arg0);
}
