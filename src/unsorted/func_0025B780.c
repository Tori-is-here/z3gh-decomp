/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/skill_cmd.c;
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
extern u8 *D_00427A04;
extern s32 func_0021E7B0(s32);
extern void set_resource_translation_context(s32, s32);
extern void collect_and_render_records_for_node(s32);
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern s32 update_render_state_token_pair(s32, s32);
extern void func_0025B480(s32 *);
void func_0025B780(s32 *a0)
{
    s32 *s1 = a0 + 12;
    s32 *s0 = (s32 *)a0[12];
    u8 *g = D_00427A04;
    s32 v;
    s32 i;
    s32 *s2;
    s32 j;
    if (func_0021E7B0(0x80000000) == 0 || *((s8 *)(((u8 *)D_00428160) + 0x89b5)) != 0) {
        return;
    }
    {
        s32 x = *((s32 *)(g + 0x10EC));
        D_004282F8 = x;
        D_00428300 = 0x4000000;
        D_004282FC = 0;
        set_resource_translation_context(x, 0x4000000);
        D_00427EB8 = 0;
    }
    collect_and_render_records_for_node(s1[1]);
    if (s0[1] == 2) {
        for (i = 0, s2 = s1; i < 2; i++, s2 += 1) {
            if (s2[3] != 0) {
                collect_and_render_records_for_node(s2[3]);
            }
            v = update_render_state_token_pair(2, 0x335AB);
            if (s2[7] != 0) {
                collect_and_render_records_for_node(s2[7]);
            }
            update_render_state_token_pair(2, v);
        }

        collect_and_render_records_for_node(s1[2]);
        func_0025B480(s0);
        if (s1[9] != 0) {
            collect_and_render_records_for_node(s1[9]);
        }
    }
    for (j = 0; j < 2; j++, s1 += 1) {
        if (((void *)s1[11]) != 0) {
            collect_and_render_records_for_node(s1[11]);
        }
    }
}
