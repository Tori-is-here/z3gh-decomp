#include "common.h"

void func_00171D68(void);

extern volatile s32 D_003D9AF4;

void func_00171DE8(void)
{
    if (D_003D9AF4 == 0) {
        func_00171D68();
    }
    D_003D9AF4 += 1;
}
