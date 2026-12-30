#include "m2c_prelude.h"
#include "task_callback.h"

void func_00145040(s32, s32, s32, s32);
void func_00145200(f32, s32, s32);
s32 func_0031F3C0(s32, s32, s32);
void func_0028DFB0(s32);
extern s32 D_004283EC;
extern s32 D_004283F0;
extern s32 D_004283F4;
extern s32 D_004283F8;
extern s32 D_00428404;
extern s32 D_00428408;
extern void (*D_00428444)();
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern f32 D_004960D0[];
extern void func_002928C0();
extern void func_00293860();
extern void func_00294200();

void func_00293080(u8 *arg0)
{
    if (--D_004283F0 != 0 && !((*D_0058664E | *D_00586706) & 0x4000)) {
        return;
    }
    if ((*D_0058664E | *D_00586706) & 0x4000) {
        func_00145200(*D_004960D0, 0, 0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 3, 0);
        }
    }
    if (func_0031F3C0(D_004283EC, 0, 1)) {
        func_0028DFB0(4);
        set_task_callback(arg0, func_00294200);
        D_004283F8 = 3;
        D_00428444 = func_002928C0;
        D_004283F4 = 1;
    } else {
        D_00428404 = 0;
        D_00428408 = 0;
        func_0028DFB0(0x20);
        set_task_callback(arg0, func_00293860);
    }
}
