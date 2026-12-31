#include "m2c_prelude.h"
#include "task_callback.h"
extern s32 g_card_status, g_card_result, g_card_transferred;
extern u8 *g_card_buffer;
extern s32 D_00427C58, D_004283E0, D_004283EC, D_004283F4, D_004283F8, D_00428408;
extern u8 *D_00428410;
extern u8 *D_00428424;
extern u8 *D_00428450;
extern void (*D_00428444)();
extern char D_00422EA0[];
extern char D_00422FC8[];
extern u8 D_0046A5B0[];
extern s8 D_0046A5B1[];
extern s32 func_00125608(void *, void *, u32);
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern s32 func_001F2300(void *, s32);
extern void func_001F2510(void *);
extern void func_001F2650(void *, void *);
extern void func_001F2B90(void *, void *);
extern void func_0028DFB0(s32);
extern s32 func_0031F950(s32, s32, const char *, void *, s32);
extern void func_00291E70();
extern void func_002928C0();
extern void func_00293570();
extern void func_002941B0();
extern void func_00294200();

void func_00291950(void *task)
{
    s32 same;

    switch (g_card_status) {
    case 2:
        if (g_card_transferred == 0xD6C0)
            goto loaded;
    case 3:
        if (g_card_result <= -11) {
            func_0028DFB0(4);
            goto rejected;
        }
        break;
    default:
        return;
    }
failed:
    switch (D_00427C58) {
    case 2:
    case 4:
    case 5:
        if (D_00428408 == 0) {
            func_0028DFB0(0x1C);
            goto blocked;
        }
    save:
        if (D_00427C58 == 4 || D_00427C58 == 2)
            goto prepare;
    write:
        if (func_0031F950(D_004283EC, 0, D_00422EA0, D_00428410, 0xD6C0) != 0) {
            func_0028DFB0(0x1C);
            set_task_callback(task, func_002928C0);
        } else {
            func_0028DFB0(0x1A);
            set_task_callback(task, func_00291E70);
        }
        return;
    blocked:
        set_task_callback(task, func_00294200);
        D_00428444 = func_002928C0;
        break;
    case 8:
    case 9:
    case 10:
        func_0028DFB0(0x2B);
        set_task_callback(task, func_00294200);
        D_00428444 = func_002928C0;
        D_004283F4 = 1;
        break;
    default:
        func_0028DFB0(0x18);
        set_task_callback(task, func_00294200);
        D_00428444 = func_002941B0;
        D_004283F4 = 1;
        break;
    }
    return;
rejected:
    set_task_callback(task, func_00294200);
    D_004283F8 = 3;
    D_00428444 = func_002928C0;
    return;
loaded:
    D_00428450 = g_card_buffer;
    g_card_buffer = 0;
    if (func_001F2300(D_00428450, 0xD6C0) != 0) {
        release_pool_block(D_00428450);
        D_00428450 = 0;
        goto failed;
    }
    if (D_00428424 == 0 || func_00125608(D_00428450 + 0x30, D_00428424, 0x24) == 0)
        same = 1;
    else
        same = 0;
    release_pool_block(D_00428450);
    D_00428450 = 0;
    switch (D_00427C58) {
    case 2:
        if (D_00428408 == 0) {
            func_0028DFB0(0x15);
            set_task_callback(task, func_00294200);
            D_00428444 = func_00293570;
            D_004283F4 = 1;
            break;
        }
        goto save;
    case 5:
    case 4:
        if (D_00428408 == 0 && same == 0) {
            if (D_0046A5B1[0] == 1)
                func_0028DFB0(0x14);
            else
                func_0028DFB0(0x17);
            set_task_callback(task, func_00294200);
            D_00428444 = func_00293570;
            D_004283F4 = 1;
            break;
        }
        goto save;
    case 8:
    case 9:
    case 10:
        if (same == 0) {
            func_0028DFB0(0x2B);
            set_task_callback(task, func_00294200);
            D_00428444 = func_002928C0;
            D_004283F4 = 1;
            break;
        }
        goto save;
    default:
        break;
    }
    return;
prepare:
    D_00428450 = allocate_pool_block(0xD6C0, 0, D_00422FC8, 0x8D3);
    func_001F2B90(D_00428450, D_0046A5B0);
    func_001F2650(D_00428450, &D_004283E0);
    func_001F2510(D_00428450);
    D_00428410 = D_00428450;
    goto write;
}
