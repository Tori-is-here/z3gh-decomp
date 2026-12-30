#include "m2c_prelude.h"

M2C_UNK func_00301E50();
M2C_UNK func_00302250();
M2C_UNK func_00302590();
s32 advance_pseudorandom_state();
M2C_UNK memcpy_001256A0();
extern M2C_UNK D_0057E8E0[];
extern M2C_UNK D_0057E8FB[];

s32 func_003032B0(u8 *arg0)
{
    u8 sp30[0x1B];
    s32 temp_s1;
    u64 temp_a1;
    temp_s1 = advance_pseudorandom_state(0x10) << 0x10 & 0xFFFF0000;
    temp_a1 = (u32)(temp_s1 | advance_pseudorandom_state(0x10) & 0xFFFF);
    *((s16 *)arg0) = *((s16 *)arg0) + 7;
    *((s16 *)(arg0 + 4)) = *((s16 *)(arg0 + 4)) + 7;
    *((s16 *)(arg0 + 6)) = *((s16 *)(arg0 + 6)) + 7;
    *((s16 *)(arg0 + 10)) = *((s16 *)(arg0 + 10)) + 7;
    *((s16 *)(arg0 + 0xc)) = *((s16 *)(arg0 + 0xc)) + 7;
    *((s16 *)(arg0 + 0xe)) = *((s16 *)(arg0 + 0xe)) + 7;
    *((s16 *)(arg0 + 0x10)) = *((s16 *)(arg0 + 0x10)) + 7;
    *((s16 *)(arg0 + 0x12)) = *((s16 *)(arg0 + 0x12)) + 7;
    *((s16 *)(arg0 + 0x14)) = *((s16 *)(arg0 + 0x14)) + 0x12C;
    *((s16 *)(arg0 + 0x16)) = *((s16 *)(arg0 + 0x16)) + 0x12C;
    *((s16 *)(arg0 + 0x18)) = *((s16 *)(arg0 + 0x18)) + 0x12C;
    *((s16 *)(arg0 + 0x1a)) = *((s16 *)(arg0 + 0x1a)) + 0x12C;
    *((s16 *)(arg0 + 0x1c)) = *((s16 *)(arg0 + 0x1c)) + 0x12C;
    *((s16 *)(arg0 + 0x1e)) = *((s16 *)(arg0 + 0x1e)) + 0x12C;
    *((s16 *)(arg0 + 0x20)) = *((s16 *)(arg0 + 0x20)) + 0x12C;
    func_00302590(arg0, temp_a1, &sp30);
    memcpy_001256A0(D_0057E8FB, &sp30, 0x1B);
    func_00302250(&sp30);
    memcpy_001256A0(D_0057E8E0, &sp30, 0x1B);
    func_00301E50(arg0, &sp30);
    return 0;
}
