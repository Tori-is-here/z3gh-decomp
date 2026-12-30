#include "m2c_prelude.h"
#include "task_callback.h"
extern u8 *D_0042846C;
extern s32 func_00230260(void *);
extern void func_002952A0(void *, void *, void *, void *, s16 *, s32, s32, s32);
extern void func_002A2700();
void func_002A28E0(void *task)
{
    if (func_00230260(*(void **)(D_0042846C + 0x90)) == 0xFF) {
        s16 commands[12] = {0xD, 0xA, 0x8006, -1, 0xE, 0xB, 0x8007, -1, 0xFF, 0, 0, 0};
        u8 *context = D_0042846C;
        func_002952A0(context + 0x10, context + 0x64, context + 0x68, context + 0x6C, commands, 0x8000, 0x10000, 0x200000);
        set_task_callback(task, func_002A2700);
    }
}
