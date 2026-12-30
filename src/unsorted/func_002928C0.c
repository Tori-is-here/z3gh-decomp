#include "m2c_prelude.h"
void func_00145200(float, s32, s32);
M2C_UNK func_00145040();
M2C_UNK func_0028DFB0();
extern void func_002941B0(), func_002941C0(), func_00294200(), func_0028FEF0(), func_002916C0();
extern s32 D_00427C58, D_004283F4, D_004283FC, D_00428404, D_00428408;
extern void (*D_00428444)();
extern u16 D_0058664E[], D_00586706[];
extern f32 D_004960D0[];
void func_002928C0(u8 *arg0)
{
    if (!((*D_0058664E | *D_00586706) & 0x4000)) {
        return;
    }
    func_00145200(*D_004960D0, 0, 0);
    if (!(*D_004960D0 <= 0.0f))
        func_00145040(0, 0, 3, 0);
    switch (D_00427C58) {
    case 0:
        func_0028DFB0(2);
        *((void **)(arg0 + 0x1C)) = (func_00294200 == 0) ? (0) : (func_00294200);
        D_00428444 = func_0028FEF0;
        D_004283F4 = 1;
        break;

    case 2:
        func_0028DFB0(-1);
        *((void **)(arg0 + 0x1C)) = (func_002941C0 == 0) ? (0) : (func_002941C0);
        D_00428444 = func_002941B0;
        break;

    case 4:

    case 5:

    case 9:

    case 10:

    case 8:
        func_0028DFB0(D_004283FC);
        *((void **)(arg0 + 0x1C)) = (func_00294200 == 0) ? (0) : (func_00294200);
        D_004283F4 = 0;
        D_00428404 = 0;
        D_00428444 = func_002916C0;
        D_00428408 = 0;
        break;

    default:
        func_0028DFB0(-1);
        *((void **)(arg0 + 0x1C)) = (func_002941C0 == 0) ? (0) : (func_002941C0);
        D_00428444 = func_002941B0;
        break;
    }
}
