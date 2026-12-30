#include "m2c_prelude.h"
extern void func_00265430(s32);
typedef void (*FadeDraw)(f32);
extern FadeDraw D_0040B9A0[];
extern FadeDraw D_0042835C;
extern s32 D_004285B4, D_00428348, D_00428354;
extern f32 D_0042834C;
void func_00266F50(void)
{
    s32 mode, count;
    FadeDraw progress;
    if ((mode = D_00428348) == 0) {
        if ((progress = D_0042835C) != 0)
            progress(D_0042834C);
    } else {
        D_0040B9A0[mode](D_0042834C);
    }
    if (D_0042834C == 1.0f) {
        if (D_004285B4 != 0) {
            D_00428354 += 1;
            if ((count = D_00428354) >= 0x14)
                func_00265430(count - 0x14);
        } else {
            D_00428354 = 0;
        }
    } else {
        D_00428354 = 0;
    }
}
