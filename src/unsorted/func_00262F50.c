#include "m2c_prelude.h"

M2C_UNK func_00211810();
extern s32 D_00428160;

s32 func_00262F50(void *arg0, void *arg1)
{
    volatile u8 sp10[0xB0];
    void *temp_v0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v1;
    int new_var;
    s32 value;
    temp_v0 = *((void **)(((s8 *)arg1) + 0x2C));
    temp_a1 = *((s32 *)(((s8 *)temp_v0) + 8));
    temp_a3 = *((s32 *)(((s8 *)temp_v0) + 4));
    temp_a2 = *((s32 *)temp_v0);
    value = *((s32 *)(((s8 *)temp_v0) + 0xC));
    new_var = temp_a1 * 4;
    temp_v1 = *((s32 *)(((s8 *)(new_var + D_00428160)) + 0x8974));
    *((volatile s16 *)(sp10 + 0x90)) = value;
    *((volatile s32 *)(sp10 + 0x6C)) = temp_v1;
    *((volatile s16 *)(sp10 + 0x9C)) = temp_a3;
    *((volatile s16 *)(sp10 + 0xA8)) = temp_a2;
    func_00211810(sp10);
    return 1;
}
