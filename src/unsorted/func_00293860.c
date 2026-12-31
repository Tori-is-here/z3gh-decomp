#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Port {
    s32 is_ready;
    u8 unknown_04[0x3C];
} Port;

extern s32 func_0031F480(s32, s32);
extern s32 func_0031F500(s32, s32, void *, void *, s32);
extern void func_0028DFB0(s32);
extern void func_002924F0();
extern void func_002928C0();
extern void func_00292A80();
extern void func_002931B0();
extern void func_00293280();
extern void func_00293570();
extern void func_00294200();
extern s32 g_card_status, g_card_result;
extern s32 D_00427C58, D_004283EC, D_004283F4, D_004283F8, D_00428404, D_00428408;
extern TaskCallback D_00428444;
extern u8 D_00422F50[], D_0055EA80[];
extern Port D_00586584[];
extern s8 D_0046A5B1[];

static inline void show_text(void *task, s32 text, TaskCallback next)
{
    func_0028DFB0(text);
    set_task_callback(task, func_00294200);
    D_00428444 = next;
}

void func_00293860(void *task)
{
    switch (g_card_status) {
    case 2:
        break;
    case 3:
        g_card_result = -5;
        break;
    default:
        return;
    }
    switch (g_card_result) {
    case -1:
    case -2:
        if (D_00427C58 != 8 && D_00427C58 != 9 && D_00427C58 != 10) {
            show_text(task, 0x17, func_002924F0);
            goto done;
        }
    case 0:
        if (D_00586584[D_004283EC].is_ready != 0) {
            if (func_0031F500(D_004283EC, 0, D_00422F50, D_0055EA80, 6) != 0)
                goto failed;
            set_task_callback(task, func_00292A80);
        } else {
            switch (D_00427C58) {
            case 0:
            case 2:
                if (D_00428404 != 0) {
                    if (func_0031F480(D_004283EC, 0) == 0) {
                        func_0028DFB0(0xC);
                        set_task_callback(task, func_002931B0);
                        break;
                    } else {
                        goto failed;
                    }
                } else {
                    show_text(task, 6, func_00293280);
                    D_004283F4 = 1;
                }
                break;
            case 5:
            case 4:
                if (D_00428404 != 0) {
                    if (func_0031F480(D_004283EC, 0) == 0) {
                        func_0028DFB0(0xC);
                        set_task_callback(task, func_002931B0);
                        break;
                    } else {
                        goto failed;
                    }
                } else if (D_00428408 != 0) {
                    show_text(task, 6, func_00293280);
                    D_004283F4 = 1;
                    break;
                } else if (D_0046A5B1[0] != 1) {
                    show_text(task, 0x17, func_00293570);
                    D_004283F4 = 1;
                    break;
                } else {
                    D_00428408 = 1;
                }
                break;
            case 8:
            case 9:
            case 10:
                func_0028DFB0(0x19);
                set_task_callback(task, func_00294200);
                D_004283F8 = 3;
                D_00428444 = func_002928C0;
                break;
            default:
                goto failed;
            }
        }
    done:
        return;
    case -5:
    default:
    failed:
        switch (D_00427C58) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
            func_0028DFB0(4);
            set_task_callback(task, func_00294200);
            D_004283F8 = 3;
            D_00428444 = func_002928C0;
            break;
        }
    }
}
