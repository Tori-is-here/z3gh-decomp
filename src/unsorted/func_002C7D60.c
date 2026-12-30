#include "m2c_prelude.h"

M2C_UNK func_0020BB50();
M2C_UNK func_00217390();
M2C_UNK func_00217620();
M2C_UNK func_002482E0();
M2C_UNK func_002C6A40();
M2C_UNK func_002D27C0();
M2C_UNK memset_00125858();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_004279D0;
extern u8 *D_00427D24;

void func_002C7D60(void)
{
    u8 *temp_a0;
    func_00217620(-1, -1);
    func_00217390();
    retire_tcb_records_by_masks(0x400, 0x20000, 0);
    memset_00125858(D_004279D0, 0, 0xA0);
    M2C_FIELD(D_00427D24, s32 *, 0x1C0) = M2C_FIELD(D_00427D24, s32 *, 0x1C0) & ~2;
    temp_a0 = (u8 *)M2C_FIELD(D_00427D24, s32 *, 0x1A8);
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        M2C_FIELD(D_00427D24, s32 *, 0x1A8) = 0;
    }
    func_0020BB50(0x400010, 1);
    func_0020BB50(0x400020, 1);
    func_0020BB50(0x400008, 1);
    func_002482E0();
    func_002D27C0();
    func_002C6A40();
}
