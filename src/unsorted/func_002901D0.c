#include "m2c_prelude.h"

void func_00145040(s32, s32, s32, s32);
void func_00145200(s32, s32, f32);
void func_0028DFB0(s32);
void func_002941B0();
void func_002941C0();
extern s32 D_004283F0;
extern s32 D_004283F8;
extern u8 *D_0042843C;
extern void *D_00428444;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004960D0[];

void func_002901D0(void)
{
    if (--D_004283F0 != 0 && !((*D_0058664E | *D_00586706) & 0x4000)) {
        return;
    }
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f)) {
        func_00145040(0, 0, 3, 0);
    }
    D_004283F8 = 1;
    func_0028DFB0(-1);
    {
        u8 *p;
        p = D_0042843C;
        *((void **)(p + 0x1C)) = (func_002941C0 == 0) ? (0) : (func_002941C0);
    }
    D_00428444 = func_002941B0;
}
