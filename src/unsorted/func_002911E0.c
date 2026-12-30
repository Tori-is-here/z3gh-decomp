#include "m2c_prelude.h"
typedef void (*TaskCallback)();
typedef struct Task { u8 prefix[0x1C]; TaskCallback callback; } Task;
extern void func_0028DFB0(s32);
extern void func_00294200(void *);
extern void func_00290F20(u8 *);
extern void func_002928C0(u8 *);
extern s32 D_004285F8, D_004285FC, D_004283EC;
extern s32 D_004283F4, D_004283F8, D_00428400;
extern TaskCallback D_00428444;

void func_002911E0(Task *task)
{
    switch (D_004285F8) {
    case 2:
        break;

    case 3:
        D_004285FC = -5;
        break;

    default:
        return;
    }

    D_00428400 = 0;
    switch (D_004285FC) {
    case -1:

    case -2:

    case 0:
        func_0028DFB0(D_004283EC + 11);
        task->callback = (func_00294200 == 0) ? (0) : (func_00294200);
        D_00428444 = func_00290F20;
        D_004283F4 = 1;
        return;

    case -5:

    default:
        func_0028DFB0(4);
        task->callback = (func_00294200 == 0) ? (0) : (func_00294200);
        D_004283F8 = 3;
        D_00428444 = func_002928C0;
        D_004283F4 = 1;
        return;
    }
}
