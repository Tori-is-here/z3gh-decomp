/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/unk_old_00131700.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef unsigned __int128 u128;
typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4;
typedef struct Q4 {
    u128 q[4];
} Q4;
extern s32 D_00427EE8;
extern u8 D_00427EEC[4];
extern Q4 D_004345D0, D_00434610, D_00434650;
extern s32 D_004124D0[4], D_004124E0[4], D_004124F0[4], D_00412500[4];
extern Vec4 D_00412590[4];
void set_render_context_mode(s32 mode)
{
  f32 zero[4] = {0};
  s32 i;
  D_00427EE8 = mode;
  switch (mode)
  {
    case 0:
      *((Q4 *) D_004124D0) = D_004345D0;
      break;

    case 1:
      *((Q4 *) D_004124D0) = D_00434610;
      *((Q4 *) D_00412590) = D_00434650;
      for (i = 0; i < 4; i++)
    {
      if (D_00427EEC[i] == 0)
      {
        D_004124D0[i] = 0;
        D_004124E0[i] = 0;
        D_004124F0[i] = 0;
        D_00412500[i] = 0;
        D_00412590[(int) i].x = zero[0];
        D_00412590[i].y = zero[1];
        D_00412590[i].z = zero[2];
        D_00412590[i].w = zero[3];
      }
    }

      break;

    case 2:
      break;

  }

}
