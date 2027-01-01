#include "common.h"

extern s32 (*D_003C7D8C)(s32);
extern s32 D_003C7D90;

void func_00163170(void)
{
    if (D_003C7D8C != NULL) {
        D_003C7D8C(D_003C7D90);
    }
}
