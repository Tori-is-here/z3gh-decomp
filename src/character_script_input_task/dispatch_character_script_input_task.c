#include "m2c_prelude.h"

extern void *D_004209B0[];
extern u8 *D_00428160;

void dispatch_character_script_input_task(s32 arg0)
{
    u8 *temp_a0;
    if (M2C_FIELD(D_00428160, s32 *, 0x892C) != 0) {
        return;
    }
    temp_a0 = (unsigned char *)(arg0 + 0x30);
    ((void (*)(u8 *))D_004209B0[M2C_FIELD(temp_a0, s32 *, 4)])(temp_a0);
}
