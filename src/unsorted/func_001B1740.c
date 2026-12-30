/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btl_main.c;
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
#ifndef BATTLE_STAGE_H
#define BATTLE_STAGE_H
#endif
extern void set_character_resource_pool_mode_flags(s32, s32);
extern void *register_tcb(void (*update)(void *), void *, s32, s32, s32, char *);
void func_001B1740(void *);
extern s8 D_0046A5B0[];
extern s32 (*D_0041F8B0[])(void *);
extern void retire_tcb_record(void *);
extern char D_0041FA00[];
void func_001B23B0(Fighter *f);
void func_001B1740(void *f)
{
    s32 *q;
    u8 *bw;
    s32 (**pf)(void *);
    s32 ret;
    q = (s32 *)(((u8 *)f) + 0x30);
    switch (*D_0046A5B0) {
    default:
        return;

    case 3:

    case 9:

    case 0xF:

    case 0x12:

    case 0x14:

    case 0x15:

    case 0x19:
        *q = *q - 1;
        if (*q < 0) {
            set_character_resource_pool_mode_flags(2, 0);
            bw = (u8 *)D_00428160;
            pf = D_0041F8B0;
            while (*pf != NULL) {
                ret = (*pf)(bw + 0x690);
                if (((void *)ret) != 0) {
                    *((s32 *)(bw + 0x89b0)) = ret;
                }
                pf++;
            }

            retire_tcb_record(f);
            register_tcb((void (*)(void *))func_001B23B0, 0, 0x4000, 0x20, 0x80000000, D_0041FA00);
            return;
        }
        break;
    }
}

#undef AFAB0_LEAF
