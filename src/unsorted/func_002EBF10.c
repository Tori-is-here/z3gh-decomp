#include "m2c_prelude.h"
s32 func_002BC250();
M2C_UNK func_002BC280();
M2C_UNK func_002EBAA0();
extern u8 D_00578810[];
extern void func_002EC050();

typedef struct {
    s8 pad_0[0x2];
    s8 unk_2;
    s8 pad_3[0x9];
    u8 *unk_C;
} S_temp_s2;
typedef struct {
    s8 pad_0[0x78];
    u32 unk_78;
} S_temp_s1;

void func_002EBF10(u8 *arg0)
{
    s32 sp50[8];
    s32 *values;
    S_temp_s2 *temp_s2;
    S_temp_s1 *temp_s1;
    u32 temp_v1;
    s32 temp_s0;
    s32 var_s0;
    temp_s2 = (S_temp_s2 *)(*((u8 **)(arg0 + 0x30)));
    temp_s1 = (S_temp_s1 *)temp_s2->unk_C;
    func_002EBAA0(temp_s2);
    switch (*D_00578810) {
    case 0:
        var_s0 = 0;
        break;

    case 1:

    case 2:
        var_s0 = (temp_s2->unk_2 != 0) ? (2) : (1);
        break;
    }

    if (func_002BC250(var_s0) == 9) {
        temp_s0 = *((s8 *)(temp_s1->unk_78 + 0xBA0));
        func_002BC280(var_s0, sp50);
        values = &sp50[1];
        temp_v1 = temp_s0 * 0xE;
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x44)) = values[0];
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x46)) = values[1];
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x48)) = values[2];
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x4A)) = values[3];
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x4C)) = values[4];
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x4E)) = values[5];
        *((s16 *)(temp_v1 + *((u32 *)(((u8 *)temp_s1) + 0x78)) + 0x50)) = values[6];
        *((void **)(arg0 + 0x1C)) = (func_002EC050 == 0) ? (0) : (func_002EC050);
    }
}
