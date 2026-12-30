#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_00230260();
M2C_UNK func_00298030();
extern s32 D_0055ECB8[];
extern u8 *D_0055ECC4[];
#define D_0055ECC4 (D_0055ECC4[0])
extern u32 D_0055ED24[];
extern s32 D_0055FA00[];
extern void func_0029A280();

void update_hyper_control_transition_timer_and_gate(u8 *arg0)
{
    *((u32 *)(D_0055ECC4 + 0x11D0)) = *((u16 *)(D_0055ECC4 + 0x11D0));
    *D_0055ED24 = *D_0055ED24;
    *D_0055ED24 = (u16)((short)(*((s16 *)D_0055ED24) * 0xF >> 4));
    func_00298030();
    if (func_00230260(*D_0055ECB8) != 0xFF) {
        return;
    }
    *D_0055FA00 = 0;
    *((TaskCallback *)(arg0 + 0x1C)) = checked_callback(func_0029A280);
}
