#include "m2c_prelude.h"
s32 allocate_16byte_aligned_block(s32);
extern s32 D_00428030;
extern s8 D_00428088;
extern s32 D_0042809C;
extern s32 D_004280A8;
extern s8 D_004280D4;
extern s32 D_004280F4;
extern s32 D_00428104;
u8 *func_00131520(s32 arg0, s32 arg1, s32 arg2, s64 *arg3) {
 s32 var_a1, var_a0, var_v1, var_v1_3;
 u8 *temp_v0;
 temp_v0 = (u8 *)(u32)allocate_16byte_aligned_block(0x60);
 var_a1 = -1;
 var_v1 = D_0042809C;
 while (var_v1 != 0) {var_a1++; var_v1 >>= 1;}
 if (D_0042809C != (1 << var_a1)) var_a1++;
 var_a0 = -1;
 var_v1 = D_004280A8;
 while (var_v1 != 0) {var_a0++; var_v1 >>= 1;}
 if (D_004280A8 != (1 << var_a0)) var_a0++;
 var_v1_3 = D_00428104;
 if (D_00428088 == 1) {
 var_v1_3 = D_00428030 != 0 ? D_004280F4 : D_00428104;
 }
 *(s32 *)(temp_v0 + 0) = 0;
 *(s32 *)(temp_v0 + 4) = 0x11000000;
 *(s32 *)(temp_v0 + 8) = 0x13000000;
 *(s32 *)(temp_v0 + 12) = 0x50000004;
 *(s128 *)(temp_v0 + 0x10) = 0x000000000000000E1000000000008003ULL;
 *(s64 *)(temp_v0 + 0x28) = 0x3F;
 *(s64 *)(temp_v0 + 0x30) = (s32)((arg1 << 5) | 1 | (arg1 << 6));
 *(s64 *)(temp_v0 + 0x38) = (s32)(arg0 + 0x14);
 *(s32 *)(temp_v0 + 0x40) = ((var_a0 & 3) << 30) | ((var_a1 << 26) | ((D_004280D4 << 20) | ((var_v1_3 << 5) | (((u32)(D_0042809C + 0x3F) >> 6) << 14))));
 *(s32 *)(temp_v0 + 0x44) = (arg2 * 8) | ((var_a0 >> 2) | (arg3 != 0 ? 0 : 4));
 *(s64 *)(temp_v0 + 0x48) = (s32)(arg0 + 6);
 if (arg3 != 0) *(s64 *)(temp_v0 + 0x50) = *arg3;
 else *(s64 *)(temp_v0 + 0x50) = (s128)0x8000000080;
 *(s64 *)(temp_v0 + 0x58) = 0x3B;
 return temp_v0;
}
