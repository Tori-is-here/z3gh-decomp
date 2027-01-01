#include "common.h"

extern s32 (*D_003B7888)(s32, s32);
extern s32 D_003B788C;

s32 func_001517A8(s32 arg0)
{
    if (D_003B7888 != NULL) {
        D_003B7888(D_003B788C, arg0);
    }
    return 0;
}
