#include "common.h"

s32 func_001714F0(s32, ...);

extern volatile s32 D_003D9AF8;
extern volatile s32 D_003D9AFC;
extern volatile s32 D_0041C498;
extern s32 (*D_00439468)(s32);

void func_00171330(s32 arg0)
{
    if ((*(s32(**)(s32))((u8 *)&D_00439468)) != 0) {
        D_003D9AF8 -= 1;
        if (D_003D9AF8 == 0) {
            if (D_003D9AFC != arg0) {
                func_001714F0((s32)&D_0041C498, D_003D9AFC, arg0);
            }
            D_003D9AFC = 0;
        }
        (*(s32(**)(s32))((u8 *)&D_00439468))((*(s32 *)((u8 *)&D_00439468 + 4)));
    }
}
