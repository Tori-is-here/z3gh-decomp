#include "common.h"

extern volatile s32 D_003BB414;
extern volatile s32 D_003BC5BC;
extern s32 D_003BC4A4;
extern volatile s32 D_003BC4E8;
extern volatile s32 D_003BC540;
extern volatile s32 D_003BC4F0;
extern volatile s32 D_003BC544;
extern volatile s32 D_003BC4EC;
extern volatile s32 D_003BC53C;
extern volatile s64 D_003BC530;
extern s32 (*D_003BC5C0)(s32);

void func_00158538(s32);
s32 func_00158A90(void);
s32 func_00171C80(void);

s32 func_00159330(s32 arg0)
{
    D_003BB414++;

    if (D_003BC5BC == 0) {
        D_003BC5BC = 1;
        if (D_003BC4A4 > 0) {
            if (D_003BC4E8 != 1)
                func_00158538(D_003BC540);
            if (D_003BC4F0 != 1)
                func_00158538(D_003BC544);
            if (func_00158A90() == 1) {
                if (D_003BC4EC != 1)
                    func_00158538(D_003BC53C);
            }
            D_003BC530++;
        }
        func_00171C80();
        D_003BC5BC = 0;
    }
    if (D_003BC5C0 != NULL)
        return D_003BC5C0(arg0);
    return 0;
}
