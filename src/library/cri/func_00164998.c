#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    char text[12];
} Entry;

extern Entry D_00436AD0[];
extern char D_00436AD4[][16];

void func_001631A0(const char *);

extern const char D_0041A0C0[];

char *func_00164998(s32 *arg0)
{
    s32 i;

    if (arg0 == NULL) {
        func_001631A0(D_0041A0C0);
        return NULL;
    }
    for (i = 0; i < 32; i++)
        if (D_00436AD0[i].unknown_00 == *arg0)
            break;
    return D_00436AD4[i];
}
