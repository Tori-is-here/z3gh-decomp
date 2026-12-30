/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/unk_old_00145490.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct VramBuf {
    s8 mode;
    s8 mode2;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 pad2C[5];
} VramBuf;
extern u32 D_00427954;
extern u32 D_00427958;
extern u32 D_0042795C;
extern u32 D_00427960;
extern u32 D_00427968;
extern u32 D_0042796C;
extern s32 D_00428004;
extern s32 D_00428008;
extern void *D_0042801C;
extern void *D_00428020;
extern u32 D_00428024;
extern u32 D_00428028;
extern VramBuf D_004364C0[2];
void prepare_dual_context_records(s32);
typedef struct VramArea {
    u32 count;
    u32 base;
    u32 size;
    u32 base2;
    u32 size2;
    void *list;
    u32 buf;
} VramArea;
void prepare_dual_context_records(s32 mask)
{
  VramArea a[2] = {0};
  s32 i;
  VramBuf *p;
  VramArea *q;
  a[0].count = D_00428004;
  a[0].base = D_0042795C;
  a[0].size = D_00427954;
  a[0].base2 = (0x3FC0u - D_0042796C) - D_00427968;
  a[0].size2 = D_00427968;
  a[0].list = D_0042801C;
  a[0].buf = D_00428024;
  a[1].count = D_00428008;
  a[1].base = D_00427960;
  a[1].size = D_00427958;
  a[1].base2 = 0x3FC0u - D_0042796C;
  a[1].size2 = D_0042796C;
  a[1].list = D_00428020;
  a[1].buf = D_00428028;
  mask++;
  p = D_004364C0;
  for (i = 0; i < 2; i++, mask >>= 1, p++)
  {
    if (mask & 1)
    {
      q = &a[i];
      p->h2 = 0;
      p->h4 = q->count;
      p->h6 = q->base;
      p->h8 = q->size + q->base;
      p->hA = p->h6;
      p->hC = q->base2;
      p->hE = q->size2 + q->base2;
      p->h10 = p->hC;
      p->h12 = p->h14;
      p->h16 = p->h14;
      p->w24 = (s32) q->list;
      p->w28 = q->buf;
    }
  }

}
