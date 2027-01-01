#include "common.h"

extern s32 (*D_003CF91C)(s32, s32);
extern s32 D_003CF920;

void func_0016C4E0(s32 arg0)
{
    if (D_003CF91C != NULL) {
        D_003CF91C(D_003CF920, arg0);
    }
}
