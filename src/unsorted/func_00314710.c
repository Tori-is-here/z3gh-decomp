#include "m2c_prelude.h"
#include "chooser_tcb.h"
#include "task_callback.h"

s8 func_00282AF0(void *);
void func_002831D0(u8 *);
extern u8 *func_00319140(u8,u8,u8);
extern s8 D_00543C2E[];
extern void func_003146C0(tcb_record *);

void func_00314710(u8 *arg0)
{
    u8 temp_a1;
    u8 *temp_s0;
    temp_s0 = arg0 + 0x30;
    if (func_00282AF0(*((u8 **)temp_s0)) < 8) {
        return;
    }
    func_002831D0(*((u8 **)temp_s0));
    *((u8 **)temp_s0) = 0;
    D_00543C2E[*((u8 *)(temp_s0 + 0xD))] = -2;
    if (*(*((u8 **)(temp_s0 + 8)) + 0x10) == 2) {
        *((void **)(arg0 + 0x1C)) = 0;
    } else {
        temp_a1 = *(temp_s0 + 0x11);
        *((u8 **)(temp_s0 + 4)) = func_00319140(*(temp_s0 + 0x12), temp_a1, temp_a1);
        ((tcb_record *)arg0)->frame_callback = checked_callback(func_003146C0);
    }
}
