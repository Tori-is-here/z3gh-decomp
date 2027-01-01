#include "common.h"

void func_001592F0(void);
void func_00159308(void);
void func_00160A70(void);
void func_001574C8(void);

extern s32 D_003BC5B8;

void func_001596B8(void)
{
    func_001592F0();
    if (D_003BC5B8 == 0) {
        D_003BC5B8 = 1;
        func_00159308();
        func_00160A70();
        func_001574C8();
        D_003BC5B8 = 0;
        return;
    }
    func_00159308();
}
