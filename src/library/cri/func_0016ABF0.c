#include "common.h"

typedef struct Name {
    char text[6];
} Name;

extern char D_003CA620[];
extern const char D_0041B360[];

char *strcpy_001283D8(char *, const char *);
void *memcpy(void *, const void *, u32);

void func_0016ABF0(const char *arg0)
{
    if (arg0 == NULL) {
        memcpy(D_003CA620, D_0041B360, 6);
    } else
        strcpy_001283D8(D_003CA620, arg0);
}
