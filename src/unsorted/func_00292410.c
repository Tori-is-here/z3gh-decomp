#include "m2c_prelude.h"
typedef void (*TaskCallback)();
typedef struct Task { u8 prefix[0x1C]; TaskCallback callback; } Task;
extern s32 func_0031F6A0(s32,s32,const char *);
extern void func_0028DFB0(s32);
extern const char D_00423030[];
extern s32 D_004285F8, D_004285FC, D_004283EC, D_004283F8, D_00428448;
extern TaskCallback D_00428444;
extern void func_00291D70(u8 *), func_00292340(u8 *), func_002928C0(u8 *);
extern void func_00294200(void *);

void func_00292410(Task *task)
{
    switch (D_004285F8) {
    case 2:
        goto check_temp_directory;

    case 3:
        if (D_004285FC == -4)
            goto check_temp_directory;
        func_0028DFB0(0x13);
        task->callback = (func_00294200 == 0) ? (0) : (func_00294200);
        D_004283F8 = 3;
        D_00428444 = func_002928C0;
        return;

    default:
        return;
    }

check_temp_directory:
    if (func_0031F6A0(D_004283EC, 0, D_00423030) != 0) {
        task->callback = (func_00291D70 == 0) ? (0) : (func_00291D70);
        D_00428448 = 0;
    } else {
        task->callback = (func_00292340 == 0) ? (0) : (func_00292340);
    }
}
