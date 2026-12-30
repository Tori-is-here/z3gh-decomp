#include "m2c_prelude.h"
M2C_UNK func_001D86D0();
M2C_UNK func_001D8790();
M2C_UNK func_001DFBD0();
M2C_UNK reconcile_character_slot_pair_codes();
extern M2C_UNK D_003E0CD0[];
extern u8 *D_00428160;
void prepare_character_slot_resource_records(u8 *arg0)
{
    u8 *temp_s2;
    s16 temp_a1;
    s32 temp_a1_2;
    int var_s1;
    u8 *record;
    u8 *temp_v0;
    s8 *new_var3;
    s8 *new_var2;
    u8 *slot;
    var_s1 = 0;
    record = D_00428160;
    slot = arg0;
    do {
        temp_a1 = *((s16 *)(slot + 0x20));
        temp_s2 = record + 0x830;
        temp_v0 = slot + 0x10;
        *((s32 *)(record + 0x252C)) = temp_a1;
        new_var3 = temp_v0;
        *((s32 *)(record + 0x2530)) = *((s16 *)(slot + 0x22));
        switch (temp_a1) {
        case 0x41:

        case 0x43:

        case 0x45:

        case 0x49:
            if (*((s16 *)(new_var3 + 0x14)) <= 1) {
                *((s16 *)(new_var3 + 0x14)) = 1;
            }
            if (*((s16 *)(new_var3 + 0x16)) < 2) {
                *((s16 *)(new_var3 + 0x16)) = 1;
            }
            break;

        case 0x47:
            if (*((s16 *)(new_var3 + 0x14)) <= 2) {
                *((s16 *)(new_var3 + 0x14)) = 2;
            }
            if (*((s16 *)(new_var3 + 0x16)) < 3) {
                *((s16 *)(new_var3 + 0x16)) = 2;
            }
            break;

        case 0x54:
            *((s16 *)(new_var3 + 0x14)) = 1;
            *((s16 *)(new_var3 + 0x16)) = 1;
            *((s32 *)(temp_s2 + 0x1CFC)) = 0x23;
            break;

        case 0x4E:
            *((s16 *)(temp_v0 + 0x14)) = 2;
            *((s16 *)(new_var3 + 0x16)) = 2;
            *((s32 *)(temp_s2 + 0x1CFC)) = 0x23;
            break;

        case 0x4F:
            *((s16 *)(temp_v0 + 0x14)) = 3;
            *((s16 *)(new_var3 + 0x16)) = 3;
            *((s32 *)(temp_s2 + 0x1CFC)) = 0x23;
            break;
        }

        *((u8 **)(temp_s2 + 0x1CF4)) = temp_v0;
        new_var2 = D_003E0CD0;
        temp_a1_2 = *((s32 *)(temp_s2 + 0x1CFC));
        *((u8 **)(temp_s2 + 0x1CF8)) = new_var2 + temp_a1_2 * 0x174;
        func_001D8790(temp_s2, temp_a1_2 * 0x1F);
        func_001D86D0(temp_s2);
        func_001DFBD0(temp_s2);
        var_s1 += 1;
        record += 0x2030;
        slot += 0x50;
    } while (var_s1 - 1 + 1 < 4);
    reconcile_character_slot_pair_codes();
}
