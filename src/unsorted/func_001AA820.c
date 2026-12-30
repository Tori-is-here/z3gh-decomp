/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btl_cmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
typedef struct Fighter {
      u8 unk0000[0x1350];
      s32 unk1350;                         
      struct Fighter *other;               
      u8 unk1358[0x1360 - 0x1358];
      u8 unk1360[0x13A4 - 0x1360];       
      s16 unk13A4;
      u8 unk13A6[0x17E8 - 0x13A6];
      f32 unk17E8;
      f32 unk17EC;
      u8 unk17F0[0x1AC4 - 0x17F0];
      s32 unk1AC4;
      u8 unk1AC8[0x1ACE - 0x1AC8];
      s16 unk1ACE;
      u8 unk1AD0[0x1AD6 - 0x1AD0];
      s16 unk1AD6;
      f32 unk1AD8;
      f32 unk1ADC;
      u8 unk1AE0[0x1CFC - 0x1AE0];
      s32 unk1CFC;
      u8 unk1D00[0x1EE8 - 0x1D00];
      s32 unk1EE8;
      u8 unk1EEC[0x1FF8 - 0x1EEC];
      s8 unk1FF8;
} Fighter;
typedef struct BattleWork {
      u8 unk0000[0x892C];
      s32 unk892C;
      f32 unk8930;
      u8 unk8934[0x895C - 0x8934];
      s32 unk895C;
      u8 unk8960[0x8974 - 0x8960];
      Fighter *fighter[2];
      u8 unk897C[0x8984 - 0x897C];
      s16 unk8984;
      u8 unk8986[0x8992 - 0x8986];
      s16 unk8992;
      u8 unk8994[0x8AF1 - 0x8994];
      s8 unk8AF1;
      s8 unk8AF2;
      s8 unk8AF3;
} BattleWork;
extern BattleWork *D_00428160;
#endif
extern s32 func_001AA560(s32, void *, s32);
extern s32 func_001AAAB0(s32, void *);
void func_001AA820(u8 *a0)
{
    u8 *s6;
    s32 s5;
    s32 s4;
    s32 s3;
    s32 s2;
    s32 s1;
    s32 s7;
    s32 r;
    s32 a6;
    s32 p;
    f32 f;
    a6 = *((s8 *)(a0 + 0x6));
    s6 = ((u8 *)D_00428160) + a6 * 0x2030 + 0x830;
    s5 = 0;
    s7 = 0;
    if (0 < *((s16 *)a0)) {
        s3 = 0;
        s2 = 0;
        s1 = 0;
        do {
            *((s16 *)(*((s32 *)(a0 + 0x10)) + s3)) = -1;
            r = func_001AA560(*((s32 *)(*((s32 *)(a0 + 0x8)) + s2)), s6, 0);
            *((s16 *)(*((s32 *)(a0 + 0x14)) + s3)) = r;
            if (func_001AAAB0(*((s32 *)(*((s32 *)(a0 + 0x8)) + s2)), s6) != 0) {
                s4 = 0;
                if (*(a0 + 0x7) == 0) {
                    if (func_001AA9F0(*((s32 *)(*((s32 *)(a0 + 0x8)) + s2)), s6) != 0) {
                        s4 = 1;
                    }
                } else {
                    f = *((f32 *)(s6 + 0xC58));
                    p = *((s32 *)(*((s32 *)(a0 + 0x8)) + s2));
                    if (f <= *((s16 *)(p + 0x6))) {
                        if (!(f < *((s16 *)(p + 0x4)))) {
                            s4 = 1;
                        }
                    }
                }
                if (s4 != 0) {
                    *((s32 *)(*((s32 *)(a0 + 0xC)) + s1)) = *((s32 *)(*((s32 *)(a0 + 0x8)) + s2));
                    s1 += 4;
                    *((s16 *)(*((s32 *)(a0 + 0x10)) + s3)) = s5;
                    s5++;
                }
            }
            s7++;
            s3 += 2;
            s2 += 4;
        } while (s7 < *((s16 *)a0));
    }
    *((s16 *)(a0 + 0x2)) = s5;
}
