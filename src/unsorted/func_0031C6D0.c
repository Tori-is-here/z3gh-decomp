#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_0031C6D0 (.L003107A8). */

M2C_UNK func_001F3610();
M2C_UNK func_001F3620();
M2C_UNK func_00289150();
s32 func_00289170();
M2C_UNK func_002891A0();
s32 func_002ED7B0();
M2C_UNK func_002ED7D0();
M2C_UNK func_002ED840();
M2C_UNK func_002F3170();
M2C_UNK retire_tcb_record();
extern s16 D_old_0046FC50[];
extern s8 D_0046A5B1[];
extern s8 D_0046A5CC[];
extern u8 D_00495599[];
extern M2C_UNK D_00578840[];

void func_0031C6D0(u8 *arg0)
{
    s16 temp_a1;
    u8 *temp_s0;
    u8 *data;
    data = arg0 + 0x30;
    temp_a1 = *((s16 *)(data + 0x2));
    temp_s0 = arg0 + 0x30;
    switch (temp_a1) {
    case 0:
        if (*((s16 *)(data + 0x0)) < 0) {
            *((s16 *)(temp_s0 + 2)) = 2;
            break;
        }
        func_00289150(*((s16 *)(temp_s0 + 4)));
        *((s16 *)(temp_s0 + 2)) = *((s16 *)(temp_s0 + 2)) + 1;
        break;

    case 1:
        if (func_00289170() == 8) {
            func_002891A0();
            *((s16 *)(temp_s0 + 2)) = *((s16 *)(temp_s0 + 2)) + 1;
        }
        break;

    case 2:
        func_001F3620(0x18, 0);
        func_002ED840(6, -1, 0);
        *((s16 *)(temp_s0 + 2)) = *((s16 *)(temp_s0 + 2)) + 1;
        break;

    case 3:
        if (func_002ED7B0() > 2) {
            func_002ED7D0();
            *((s16 *)(temp_s0 + 2)) = *((s16 *)(temp_s0 + 2)) + 1;
            break;
        }
        break;

    case 4:
        func_002F3170(D_00578840, *D_0046A5B1, *D_0046A5CC, 0);
        func_001F3610();
        retire_tcb_record(arg0);
        break;
    }
}
