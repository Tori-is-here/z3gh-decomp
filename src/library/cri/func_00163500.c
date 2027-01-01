#include "common.h"

typedef struct Entry {
    s32 key;
    char name[12];
} Entry;

extern Entry D_00436AD0[];

s32 strncmp_001287D8(const char *, const char *, u32);
s32 strlen_001284F0(const char *);

s32 func_00163500(const char *arg0)
{
    u32 i;
    s32 length = strlen_001284F0(arg0);

    for (i = 0; i < 32; i++)
        if (strncmp_001287D8(arg0, D_00436AD0[i].name, length) == 0)
            return D_00436AD0[i].key;
    return 0;
}
