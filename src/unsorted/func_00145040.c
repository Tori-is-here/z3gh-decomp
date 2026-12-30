/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/unk_old_00142AA0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct SifClient { char pad[0x24]; s32 serve; } SifClient;
extern SifClient D_004363C0;
extern void *D_00427FA0;
extern s32 sceSifCallRpc(SifClient *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 sceSifCheckStatRpc(SifClient *);
extern s32 D_004362C0[];
s32 func_00145040(s32 a, s32 b, s32 c, s32 *out)
{
  s32 *buf;
  long long new_var;
  while (sceSifCheckStatRpc(&D_004363C0) != 0)
  {
  }

  buf = D_00427FA0;
  buf[0] = a;
  buf[1] = b;
  buf[2] = c;
  if (sceSifCallRpc(&D_004363C0, 7, (out) ? (0) : (3), D_00427FA0, 0x10, D_004362C0, 4, 0, 0) < 0)
  {
    return -1;
  }
  if (out)
  {
    if (D_004362C0[0] == (-1))
    {
      return -2;
    }
    new_var = D_004362C0[0];
    *out = new_var;
  }
  return 0;
}
