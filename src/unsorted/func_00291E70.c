#include "m2c_prelude.h"
#include "task_callback.h"

extern s32 g_card_status;
extern s32 D_00427C58;
extern s32 D_004283D0;
extern s32 D_004283EC;
extern s32 D_004283F0;
extern s32 D_004283F8;
extern u8 *D_00428410;
extern u8 *D_00428424;
extern s32 D_00428448;
extern void (*D_00428444)();
extern u8 D_0046A5B0[];
extern s64 D_0046A5B8[];
extern s32 D_0046A5C0[];
extern s8 D_0046A5C7[];
extern s8 D_0046A5C8[];
extern s8 D_0046A5C9[];
extern s8 D_0046A5D7[];
extern s8 D_0046A5D8[];
extern u8 D_0046A630[];
extern s32 D_0046A65C[];
extern s64 D_0046A668[];
extern s32 func_00125608(void *, void *, u32);
extern s32 func_001F2300(void *, s32);
extern void func_001F2510(void *);
extern void func_001F2700(void *, void *);
extern void func_0028DFB0(s32);
extern void func_00290290();
extern void func_00291D70();
extern void func_002927F0();
extern void func_002941B0();
extern void func_002941C0();
extern void func_00294200();
extern void func_00294320();

static inline void load_save(void)
{
    func_001F2300(D_00428410, 0xD6C0);
    func_001F2700(D_0046A5B0, D_00428410);
}

void func_00291E70(void *task)
{
    switch (g_card_status) {
    case 2:
        break;
    case 3:
        set_task_callback(task, func_00291D70);
        D_00428448 = 0;
        return;
    default:
        return;
    }
    if (D_00428424 != 0 && func_00125608(D_0046A630, D_00428424, 0x24) == 0) {
        load_save();
        func_001F2510(D_00428410);
    }
    D_0046A5D7[0] = D_004283EC;
    D_0046A5D8[0] = 0;
    switch (D_00427C58) {
    case 0:
        load_save();
        D_0046A5B8[0] = D_0046A668[0];
        D_0046A5C0[0] = D_0046A65C[0];
        D_0046A5C9[0] = 0;
        D_0046A5C8[0] = 0;
        D_0046A5C7[0] = 0;
        func_001F2510(D_00428410);
        func_0028DFB0(0x12);
        set_task_callback(task, func_00294200);
        D_004283F0 = 0x78;
        D_00428444 = func_00290290;
        break;
    case 4:
    case 5:
    case 2:
        D_004283F8 = 1;
        func_0028DFB0(0x1B);
        set_task_callback(task, func_00294200);
        D_004283F8 = 1;
        D_004283F0 = 0x78;
        D_00428444 = func_002927F0;
        break;
    case 8:
    case 9:
        D_004283D0 = 1;
        set_task_callback(task, func_00294320);
        break;
    case 10:
        func_0028DFB0(-1);
        D_00428444 = func_002941B0;
        D_004283F8 = 1;
        set_task_callback(task, func_002941C0);
        break;
    default:
        D_004283D0 = 1;
        set_task_callback(task, func_00294320);
        break;
    }
}
