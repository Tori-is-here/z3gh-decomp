#include "m2c_prelude.h"
u8 **func_0023C360(s32);
void *memset_00125858(void *, s32, u32);
u8 *register_tcb(void *, void *, s32, s32, s32, void *);
s32 sprintf_00127DD8(char *, void *, ...);
extern char D_00422218[];
extern s32 D_00428320;
extern s32 D_00428324;
extern u8 *D_00541C20[];
extern void *D_004089F0[];
extern void func_0023BF60();
extern void func_0023C0A0();
extern void func_0023C130();
s32 func_0023E300(s32 arg0)
{
    char sp30[16];
    u8 **slot;
    u8 *p;
    u8 *obj;
    u8 **info;
    u8 *task;
    s32 priority;
    if (D_00428320 == 0) {
        obj = 0;
    } else if (arg0 < 0 || arg0 >= 30) {
        obj = 0;
    } else {
        slot = &D_00541C20[arg0];
        if (*slot != 0) {
            obj = 0;
        } else {
            obj = register_tcb(func_0023C130, func_0023C0A0, 0x5410, 0x1000, 0x2000000, D_004089F0[arg0]);
            if (obj == 0) {
                obj = 0;
            } else {
                *slot = obj;
            }
        }
    }
    if (obj == 0)
        return 0;
    p = obj + 0x30;
    memset_00125858(p, 0, 0x30);
    *((u8 ***)(p + 0x10)) = func_0023C360(arg0);
    info = *((u8 ***)(p + 0x10));
    if (info != 0) {
        *((f32 *)(p + 4)) = *((s32 *)(*info + 0x1C));
    } else {
        *((f32 *)(p + 4)) = 60.0f;
    }
    *((s32 *)(p + 0xC)) = arg0;
    priority = 0x3A10;
    if (arg0 < 0x14) {
        priority = 0x3A88;
    }
    sprintf_00127DD8(sp30, D_00422218, arg0);
    *((u8 **)(p + 0x14)) = register_tcb(func_0023BF60, 0, priority, 0x1000, 0x2000008, sp30);
    task = *((u8 **)(p + 0x14));
    *((s32 *)(task + 0x30)) = arg0;
    *((u8 ***)(task + 0x34)) = *((u8 ***)(p + 0x10));
    if (D_00428324 == 1) {
        if (arg0 == 0x1B || arg0 == 0x1D) {
            *((s32 *)(p + 8)) = 1;
            D_00428324 = 0;
        }
    }
    return 1;
}
