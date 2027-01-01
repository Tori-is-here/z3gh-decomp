#include "common.h"

typedef struct Node {
    struct Node *next;
    s32 rest[3];
} Node;

extern Node D_0042FF80[];
extern Node *D_00430380;

s32 func_00115F00(void)
{
    s32 i;
    D_00430380 = D_0042FF80;

    for (i = 0; i < 0x40; i++)
        D_0042FF80[i].next = &D_0042FF80[i + 1];
    D_0042FF80[0x3F].next = NULL;
    return 0;
}
