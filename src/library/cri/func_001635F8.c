#include "common.h"

typedef struct Entry {
    s32 key;
    char name[12];
} Entry;

extern Entry D_00436AD0[];

u32 strlen_001284F0(const char *);

extern const char D_00419848[];

s32 strncmp_001287D8(const char *, const char *, u32);
void func_001631A0(const char *, ...);

void func_001635F8(const char *arg0)
{
    u32 i;
    u32 size;

    if (arg0 == 0) {
        func_001631A0(D_00419848);
        return;
    }
    size = strlen_001284F0(arg0);
    for (i = 0; i < 32; i++) {
        if (strncmp_001287D8(arg0, D_00436AD0[i].name, size) == 0) {
            D_00436AD0[i].name[0] = 0;
            return;
        }
    }
}
