#include "common.h"

extern volatile s32 D_003C7E00;
extern volatile s32 D_003C7E04;

void func_001661B8(s32 arg0)
{
    D_003C7E00 = D_003C7E04;
    D_003C7E04 = arg0;
}
