#include "common.h"

extern volatile s32 D_003D9AF8;
extern volatile s32 D_003D9AFC;
extern volatile s32 D_00439460;

void func_001712D0(s32 arg0)
{
    if ((*(s32(**)(s32))((u8 *)&D_00439460)) != 0) {
        (*(void (**)(s32))((u8 *)&D_00439460))((*(s32 *)((u8 *)&D_00439460 + 4)));
        if (D_003D9AF8 == 0) {
            D_003D9AFC = arg0;
        }
        D_003D9AF8 += 1;
    }
}
