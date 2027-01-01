#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
} Entry;

extern Entry D_00436990[];

Entry *func_001639F8(void)
{
    s32 i;

    for (i = 0; i < 40; i++)
        if (D_00436990[i].unknown_04 == 0)
            break;
    if (i == 40)
        return NULL;
    return &D_00436990[i];
}
